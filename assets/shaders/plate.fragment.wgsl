@group(2u) @binding(0u) var Plate : texture_2d<f32>;

struct S {
  m : vec4<f32>,
  to : vec4<f32>,
  strength : f32,
  square : f32,
  smoothed : f32,
  spare : f32,
  light : vec4<f32>,
  dark : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Placed : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = Placed.to;
      let v_4 = (v_1.xy - v_3.xy);
      var v_5 : bool;
      if (!(any((v_4 < vec2<f32>())))) {
        v_5 = any((v_4 >= v_3.zw));
      } else {
        v_5 = true;
      }
      if (v_5) {
        v_2 = vec4<f32>();
        break;
      }
      let v_6 = Placed.m;
      let v_7 = v_6.xy;
      let v_8 = v_6.zw;
      let v_9 = (v_7 + ((v_4 / v_3.zw) * v_8));
      var v_10 : vec4<f32>;
      if ((Placed.smoothed > 0.0f)) {
        let v_11 = (v_9 - vec2<f32>(0.5f));
        let v_12 = floor(v_11);
        let v_13 = (v_11 - v_12);
        let v_14 = v_13.x;
        let v_15 = (1.0f - v_14);
        let v_16 = v_13.y;
        let v_17 = (1.0f - v_16);
        let v_18 = ((v_7 + max(v_8, vec2<f32>(1.0f))) - vec2<f32>(1.0f));
        let v_19 = vec2<i32>(clamp(floor(v_12), v_7, v_18));
        let v_20 = textureLoad(Plate, vec3<i32>(v_19.x, v_19.y, 0i).xy, 0i);
        let v_21 = v_20.w;
        let v_22 = (v_20.xyz * v_21);
        let v_23 = vec2<i32>(clamp(floor((v_12 + vec2<f32>(1.0f, 0.0f))), v_7, v_18));
        let v_24 = textureLoad(Plate, vec3<i32>(v_23.x, v_23.y, 0i).xy, 0i);
        let v_25 = v_24.w;
        let v_26 = (v_24.xyz * v_25);
        let v_27 = vec2<i32>(clamp(floor((v_12 + vec2<f32>(0.0f, 1.0f))), v_7, v_18));
        let v_28 = textureLoad(Plate, vec3<i32>(v_27.x, v_27.y, 0i).xy, 0i);
        let v_29 = v_28.w;
        let v_30 = (v_28.xyz * v_29);
        let v_31 = vec2<i32>(clamp(floor((v_12 + vec2<f32>(1.0f))), v_7, v_18));
        let v_32 = textureLoad(Plate, vec3<i32>(v_31.x, v_31.y, 0i).xy, 0i);
        let v_33 = v_32.w;
        let v_34 = (v_32.xyz * v_33);
        let v_35 = ((((vec4<f32>(v_22.x, v_22.y, v_22.z, v_21) * (v_15 * v_17)) + (vec4<f32>(v_26.x, v_26.y, v_26.z, v_25) * (v_14 * v_17))) + (vec4<f32>(v_30.x, v_30.y, v_30.z, v_29) * (v_15 * v_16))) + (vec4<f32>(v_34.x, v_34.y, v_34.z, v_33) * (v_14 * v_16)));
        let v_36 = v_35.w;
        let v_37 = max(v_36, 0.00000099999999747524f);
        let v_38 = (v_35.xyz / vec3<f32>(v_37, v_37, v_37));
        v_10 = vec4<f32>(v_38.x, v_38.y, v_38.z, v_36);
      } else {
        let v_39 = ((v_7 + max(v_8, vec2<f32>(1.0f))) - vec2<f32>(1.0f));
        let v_40 = vec2<i32>(clamp(floor(v_9), v_7, v_39));
        v_10 = textureLoad(Plate, vec3<i32>(v_40.x, v_40.y, 0i).xy, 0i);
      }
      let v_41 = v_10;
      let v_42 = (v_41.w * Placed.strength);
      var v_43 : vec4<f32> = v_41;
      v_43.w = v_42;
      let v_44 = v_43;
      let v_45 = Placed.square;
      if ((v_45 <= 0.0f)) {
        v_2 = v_44;
        break;
      }
      let v_46 = floor((v_4 / vec2<f32>(v_45, v_45)));
      let v_47 = (v_46.x + v_46.y);
      var v_48 : vec3<f32>;
      if (((v_47 - (2.0f * floor((v_47 * 0.5f)))) > 0.5f)) {
        v_48 = Placed.dark.xyz;
      } else {
        v_48 = Placed.light.xyz;
      }
      let v_49 = mix(v_48, v_44.xyz, vec3<f32>(v_42, v_42, v_42));
      v_2 = vec4<f32>(v_49.x, v_49.y, v_49.z, 1.0f);
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_50 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_50);
  return v;
}
