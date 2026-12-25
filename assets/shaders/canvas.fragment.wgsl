@group(2u) @binding(0u) var Picture : texture_2d<f32>;

struct S {
  corner : vec2<f32>,
  scale : f32,
  square : f32,
  checker : vec4<f32>,
  size : vec2<f32>,
  level : f32,
  flags : f32,
  origin : vec2<f32>,
  other : vec2<f32>,
  grid : vec4<f32>,
  strengths : vec2<f32>,
  part : f32,
  spare : f32,
  light : vec4<f32>,
  dark : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Canvas : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = v_1.xy;
      let v_4 = (v_3 - Canvas.corner);
      var v_5 : vec4<f32>;
      var v_6 : vec2<f32>;
      var v_7 : f32;
      switch(0u) {
        default: {
          let v_8 = f32((1u << (u32(Canvas.level) & 31u)));
          let v_9 = Canvas.scale;
          let v_10 = (v_9 * v_8);
          let v_11 = floor((v_4 / vec2<f32>(v_10, v_10)));
          let v_12 = Canvas.size;
          let v_13 = ceil((v_12 / vec2<f32>(v_8, v_8)));
          var v_14 : bool;
          if (!(any((v_11 < vec2<f32>())))) {
            v_14 = any((v_11 >= v_13));
          } else {
            v_14 = true;
          }
          if (v_14) {
            v_5 = vec4<f32>();
            v_6 = v_12;
            v_7 = v_9;
            break;
          }
          let v_15 = vec2<i32>((Canvas.origin + v_11));
          let v_16 = textureLoad(Picture, vec3<i32>(v_15.x, v_15.y, 0i).xy, 0i);
          let v_17 = Canvas.part;
          if ((v_17 <= 0.0f)) {
            v_5 = v_16;
            v_6 = v_12;
            v_7 = v_9;
            break;
          }
          let v_18 = vec2<i32>((Canvas.other + v_11));
          let v_19 = textureLoad(Picture, vec3<i32>(v_18.x, v_18.y, 0i).xy, 0i);
          let v_20 = v_16.w;
          let v_21 = v_19.w;
          let v_22 = mix(v_20, v_21, v_17);
          let v_23 = mix((v_16.xyz * v_20), (v_19.xyz * v_21), vec3<f32>(v_17, v_17, v_17));
          let v_24 = max(v_22, 0.00000099999999747524f);
          let v_25 = (v_23 / vec3<f32>(v_24, v_24, v_24));
          v_5 = vec4<f32>(v_25.x, v_25.y, v_25.z, v_22);
          v_6 = v_12;
          v_7 = v_9;
        }
      }
      let v_26 = v_7;
      let v_27 = v_6;
      let v_28 = v_5;
      let v_29 = Canvas.checker;
      let v_30 = (v_3 - v_29.xy);
      let v_31 = u32(Canvas.flags);
      var v_32 : bool;
      if (((v_31 & 1u) != 0u)) {
        v_32 = all((v_30 >= vec2<f32>()));
      } else {
        v_32 = false;
      }
      var v_33 : bool;
      if (v_32) {
        v_33 = all((v_30 < v_29.zw));
      } else {
        v_33 = false;
      }
      if (!(v_33)) {
        v_2 = v_28;
        break;
      }
      let v_34 = Canvas.square;
      let v_35 = floor((v_4 / vec2<f32>(v_34, v_34)));
      let v_36 = (v_35.x + v_35.y);
      var v_37 : vec3<f32>;
      if (((v_36 - (2.0f * floor((v_36 * 0.5f)))) > 0.5f)) {
        v_37 = Canvas.dark.xyz;
      } else {
        v_37 = Canvas.light.xyz;
      }
      let v_38 = v_28.w;
      let v_39 = mix(v_37, v_28.xyz, vec3<f32>(v_38, v_38, v_38));
      let v_40 = select(0.0f, 1.0f, (dot(v_39, vec3<f32>(0.21259999275207519531f, 0.71520000696182250977f, 0.07220000028610229492f)) < 0.5f));
      var v_41 : f32;
      switch(0u) {
        default: {
          var v_42 : bool;
          if (!(any((v_4 < vec2<f32>())))) {
            v_42 = any((v_4 >= (v_27 * v_26)));
          } else {
            v_42 = true;
          }
          if (v_42) {
            v_41 = 0.0f;
            break;
          }
          var v_43 : bool;
          if (((v_31 & 4u) != 0u)) {
            let v_44 = Canvas.grid;
            let v_45 = v_44.xy;
            let v_46 = v_44.zw;
            v_43 = any(((floor(((v_4 - v_46) / v_45)) != floor((((v_4 - vec2<f32>(1.0f)) - v_46) / v_45))) & (v_4 >= vec2<f32>(1.0f))));
          } else {
            v_43 = false;
          }
          if (v_43) {
            v_41 = Canvas.strengths.y;
            break;
          }
          var v_47 : bool;
          if (((v_31 & 2u) != 0u)) {
            let v_48 = vec2<f32>(v_26, v_26);
            v_47 = any(((floor((v_4 / v_48)) != floor(((v_4 - vec2<f32>(1.0f)) / v_48))) & (v_4 >= vec2<f32>(1.0f))));
          } else {
            v_47 = false;
          }
          if (v_47) {
            v_41 = Canvas.strengths.x;
            break;
          }
          v_41 = 0.0f;
        }
      }
      let v_49 = v_41;
      let v_50 = mix(v_39, vec3<f32>(v_40, v_40, v_40), vec3<f32>(v_49, v_49, v_49));
      v_2 = vec4<f32>(v_50.x, v_50.y, v_50.z, 1.0f);
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_51 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_51);
  return v;
}
