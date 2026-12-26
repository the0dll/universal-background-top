out vec4 fragColor;
ivec2 nearestPixel(ivec2 p,ivec2 src,ivec2 dst){
 p.y=dst.y-1-p.y;
 ivec2 q=(2*p+1)*src/(2*dst);
 q.y=src.y-1-q.y;
 return q;
}

uniform vec4 showMask; // output, graph, foreground, edge
uniform vec4 post;
vec4 field(vec2 uv,vec3 rgb){
 vec2 sz=vec2(textureSize(sTD2DInputs[1],0));
 float planes=max(1.,showMask.y);
 sz.y/=planes;
 vec2 st=clamp(uv,.5/sz,1.-.5/sz);
 st.y=(st.y+planes-1.)/planes;
 if(showMask.w<.5 && (post.x>0. || post.y!=0.)){ivec2 d=textureSize(sTD2DInputs[0],0);vec4 r=texelFetch(sTD2DInputs[1],nearestPixel(ivec2(uv*d),ivec2(sz),d),0);return vec4(r.rgb,showMask.y<.5?r.r:clamp(r.a,0.,1.));} 
 vec4 a=textureLod(sTD2DInputs[1],st,0.);
 if(showMask.y<.5)return vec4(0.,0.,0.,a.r);
 if(planes>1.5)a=a*vec4(rgb,dot(rgb,vec3(1./3.)))+textureLod(sTD2DInputs[1],st+vec2(0,-.5),0.);
 return vec4(a.rgb,clamp(a.a,0.,1.));
}
void main(){
 ivec2 p=ivec2(gl_FragCoord.xy),sz=textureSize(sTD2DInputs[0],0);
 vec2 uv=gl_FragCoord.xy/vec2(sz);
 vec4 rgba=texelFetch(sTD2DInputs[0],p,0);
 vec4 f=field(uv,rgba.rgb);
 float m=f.a;
 if(showMask.w<.5 && post.x==0. && post.y==0.){
  ivec2 q=nearestPixel(p,textureSize(sTD2DInputs[1],0),sz);
  vec4 raw=texelFetch(sTD2DInputs[1],q,0);
  m=showMask.y<.5?raw.r:clamp(raw.a,0.,1.);
 }else if(post.x>0. || post.y!=0. || (showMask.w>.5 && showMask.y<.5)){
  float sum=0.,weight=0.,lo=m,hi=m;
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   ivec2 q=clamp(p+ivec2(i,j),ivec2(0),sz-1);
   vec3 col=texelFetch(sTD2DInputs[0],q,0).rgb;
   float t=field((vec2(q)+.5)/vec2(sz),col).a;
   float w=float((2-abs(i))*(2-abs(j)));
   if(showMask.w>.5 && showMask.y<.5)w/=1.+40.*dot(col-rgba.rgb,col-rgba.rgb);
   sum+=w*t;weight+=w;lo=min(lo,t);hi=max(hi,t);
  }
  if(showMask.w>.5 && showMask.y<.5)m=clamp(m+1.5*(m-sum/weight),lo,hi);
  m=mix(m,sum/weight,post.x);
  m=mix(m,post.y<0.?lo:hi,abs(post.y));
 }
 if(showMask.z>.5 && showMask.y>.5)rgba.rgb=clamp(rgba.rgb+f.rgb,0.,1.);
 fragColor=TDOutputSwizzle(showMask.x>0.5?vec4(vec3(m),1.):floor((floor(rgba*255.+.5)*floor(m*255.+.5)+127.)/255.)/255.);
}
