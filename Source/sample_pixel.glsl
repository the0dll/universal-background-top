out vec4 fragColor;
ivec2 nearestPixel(ivec2 p,ivec2 src,ivec2 dst){
 p.y=dst.y-1-p.y;
 ivec2 q=(2*p+1)*src/(2*dst);
 q.y=src.y-1-q.y;
 return q;
}

void main(){
 ivec2 q=nearestPixel(ivec2(gl_FragCoord.xy),textureSize(sTD2DInputs[0],0),ivec2(uTDOutputInfo.res.zw));
 fragColor=TDOutputSwizzle(texelFetch(sTD2DInputs[0],q,0));
}