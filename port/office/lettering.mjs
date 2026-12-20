// Render a proportional Latin atlas at pack time. Use the local sans face,
// keeping the game free of runtime font or text layout dependencies.
export async function lettering(sharp) {
  const cols=16, cell=48, w=cols*cell, h=6*cell;
  let svg='<svg xmlns="http://www.w3.org/2000/svg" width="'+w+'" height="'+h+'"><g font-family="sans-serif" font-size="36" fill="#ffffff">';
  for(let k=0;k<95;k++) {
    const x=(k%cols)*cell+4, y=Math.floor(k/cols)*cell+36;
    svg+='<text x="'+x+'" y="'+y+'">&#'+(k+32)+';</text>';
  }
  const pixels=await sharp(Buffer.from(svg+'</g></svg>')).ensureAlpha().raw().toBuffer();
  const advance=new Uint32Array(96);
  for(let k=0;k<95;k++) {
    const x=(k%cols)*cell, y=Math.floor(k/cols)*cell;
    let left=cell, right=0;
    for(let j=0;j<cell;j++) for(let i=0;i<cell;i++) {
      if(pixels[((y+j)*w+x+i)*4+3]>32) {
        left=Math.min(left,i);
        right=Math.max(right,i);
      }
    }
    advance[k]=right ? right-left+5:11;
  }
  return Buffer.concat([Buffer.from(advance.buffer),pixels]);
}
