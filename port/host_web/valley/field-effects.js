import * as T from './three.module.min.js'

// Deterministic flurries anchored to world coordinates. Draw one point
// cloud around the camera and fade particles near both ends of the depth range.
export function snowfall(ground) {
  const vertices = []
  let seed = 23
  for (let i = 0; i < 2800 * 3; i++) {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0
    vertices.push(seed / 4294967296)
  }
  const geometry = new T.BufferGeometry()
  geometry.setAttribute('position', new T.Float32BufferAttribute(vertices, 3))
  const time = { value: 0 }
  const snow = new T.Points(
    geometry,
    new T.ShaderMaterial({
      uniforms: { time },
      transparent: true,
      depthWrite: false,
      vertexShader: `uniform float time;
    varying float opacity;
    void main(){
      vec3 p=position*vec3(55.,18.,55.);
      p.x+=time*.38+sin(p.z+time*.8);
      p.z+=.5*sin(p.y+time);
      p.xz=mod(p.xz-cameraPosition.xz+27.5,55.)-27.5+cameraPosition.xz;
      p.y=mod(p.y-time*(.8+.55*position.x),18.);
      vec4 v=viewMatrix*vec4(p,1.);
      float d=length(v.xyz);
      opacity=.76*smoothstep(.15,1.,p.y)*smoothstep(1.,4.,d)*(1.-smoothstep(15.,27.,d));
      gl_PointSize=clamp(28./max(1.,d),1.,5.);
      gl_Position=projectionMatrix*v;
    }`,
      fragmentShader: `varying float opacity;
    void main(){
      gl_FragColor=vec4(.93,.95,1.,opacity*(1.-smoothstep(.15,.5,length(gl_PointCoord-.5))));
    }`,
    }),
  )
  snow.frustumCulled = false
  ground.add(snow)
  return (dt) => {
    time.value += dt
  }
}
