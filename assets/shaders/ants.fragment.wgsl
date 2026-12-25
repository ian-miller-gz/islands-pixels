@group(2u) @binding(0u) var Chosen : texture_2d<f32>;

struct S {
  corner : vec2<f32>,
  scale : f32,
  phase : f32,
  by : vec2<f32>,
  size : vec2<f32>,
  dark : vec4<f32>,
  light : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Ants : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = floor((v_1.xy - Ants.corner));
      var v_4 : bool;
      var v_5 : bool;
      var v_6 : f32;
      var v_7 : vec2<f32>;
      var v_8 : vec2<i32>;
      switch(0u) {
        default: {
          let v_9 = Ants.scale;
          let v_10 = (v_9 < 1.0f);
          var v_11 : i32;
          if (v_10) {
            v_11 = i32(round((1.0f / v_9)));
          } else {
            v_11 = 1i;
          }
          let v_12 = v_11;
          let v_13 = max(v_9, 1.0f);
          let v_14 = vec2<f32>(v_13, v_13);
          let v_15 = (vec2<i32>(floor(((v_3 + vec2<f32>(0.5f)) / v_14))) * vec2<i32>(v_12, v_12));
          let v_16 = vec2<i32>(Ants.by);
          var v_17 : bool;
          var v_18 : bool;
          {
            var v_19 : i32;
            v_19 = 0i;
            loop {
              let v_20 = v_19;
              if ((v_20 < v_12)) {
                let v_21 = ((v_15 - v_16) + vec2<i32>(0i, v_20));
                let v_22 = v_21.x;
                let v_23 = (v_22 >> bitcast<u32>(5i));
                let v_24 = (v_22 & 31i);
                let v_25 = v_21.y;
                var v_26 : u32;
                switch(0u) {
                  default: {
                    var v_27 : bool;
                    if (!(any((vec2<i32>(v_23, v_25) < vec2<i32>())))) {
                      v_27 = ((v_23 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_27 = true;
                    }
                    var v_28 : bool;
                    if (!(v_27)) {
                      v_28 = (v_25 >= i32(Ants.size.y));
                    } else {
                      v_28 = true;
                    }
                    if (v_28) {
                      v_26 = 0u;
                      break;
                    }
                    let v_29 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_23, v_25, 0i).xy, 0i) * 255.0f)));
                    v_26 = (((v_29.x | (v_29.y << 8u)) | (v_29.z << 16u)) | (v_29.w << 24u));
                  }
                }
                let v_30 = (v_26 >> (bitcast<u32>(v_24) & 31u));
                var v_31 : u32;
                if (((v_24 + v_12) > 32i)) {
                  let v_32 = (v_23 + 1i);
                  var v_33 : u32;
                  switch(0u) {
                    default: {
                      var v_34 : bool;
                      if (!(any((vec2<i32>(v_32, v_25) < vec2<i32>())))) {
                        v_34 = ((v_32 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_34 = true;
                      }
                      var v_35 : bool;
                      if (!(v_34)) {
                        v_35 = (v_25 >= i32(Ants.size.y));
                      } else {
                        v_35 = true;
                      }
                      if (v_35) {
                        v_33 = 0u;
                        break;
                      }
                      let v_36 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_32, v_25, 0i).xy, 0i) * 255.0f)));
                      v_33 = (((v_36.x | (v_36.y << 8u)) | (v_36.z << 16u)) | (v_36.w << 24u));
                    }
                  }
                  v_31 = (v_30 | (v_33 << (bitcast<u32>((32i - v_24)) & 31u)));
                } else {
                  v_31 = v_30;
                }
                if (((v_31 & ((1u << (bitcast<u32>(v_12) & 31u)) - 1u)) != 0u)) {
                  v_17 = true;
                  v_18 = true;
                  break;
                }
                continue;
              } else {
                v_17 = false;
                v_18 = false;
                break;
              }

              continuing {
                v_19 = (v_20 + 1i);
              }
            }
          }
          let v_37 = v_18;
          let v_38 = v_17;
          if (v_37) {
            v_4 = v_38;
            v_5 = v_10;
            v_6 = v_9;
            v_7 = v_14;
            v_8 = v_16;
            break;
          }
          v_4 = false;
          v_5 = v_10;
          v_6 = v_9;
          v_7 = v_14;
          v_8 = v_16;
        }
      }
      let v_39 = v_8;
      let v_40 = v_7;
      let v_41 = v_6;
      let v_42 = v_5;
      let v_43 = v_4;
      var v_44 : bool;
      switch(0u) {
        default: {
          var v_45 : i32;
          if (v_42) {
            v_45 = i32(round((1.0f / v_41)));
          } else {
            v_45 = 1i;
          }
          let v_46 = v_45;
          let v_47 = ((vec2<i32>(floor(((v_3 + vec2<f32>(-0.5f, 0.5f)) / v_40))) * vec2<i32>(v_46, v_46)) - v_39);
          var v_48 : bool;
          var v_49 : bool;
          {
            var v_50 : i32;
            v_50 = 0i;
            loop {
              let v_51 = v_50;
              if ((v_51 < v_46)) {
                let v_52 = (v_47 + vec2<i32>(0i, v_51));
                let v_53 = v_52.x;
                let v_54 = (v_53 >> bitcast<u32>(5i));
                let v_55 = (v_53 & 31i);
                let v_56 = v_52.y;
                var v_57 : u32;
                switch(0u) {
                  default: {
                    var v_58 : bool;
                    if (!(any((vec2<i32>(v_54, v_56) < vec2<i32>())))) {
                      v_58 = ((v_54 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_58 = true;
                    }
                    var v_59 : bool;
                    if (!(v_58)) {
                      v_59 = (v_56 >= i32(Ants.size.y));
                    } else {
                      v_59 = true;
                    }
                    if (v_59) {
                      v_57 = 0u;
                      break;
                    }
                    let v_60 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_54, v_56, 0i).xy, 0i) * 255.0f)));
                    v_57 = (((v_60.x | (v_60.y << 8u)) | (v_60.z << 16u)) | (v_60.w << 24u));
                  }
                }
                let v_61 = (v_57 >> (bitcast<u32>(v_55) & 31u));
                var v_62 : u32;
                if (((v_55 + v_46) > 32i)) {
                  let v_63 = (v_54 + 1i);
                  var v_64 : u32;
                  switch(0u) {
                    default: {
                      var v_65 : bool;
                      if (!(any((vec2<i32>(v_63, v_56) < vec2<i32>())))) {
                        v_65 = ((v_63 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_65 = true;
                      }
                      var v_66 : bool;
                      if (!(v_65)) {
                        v_66 = (v_56 >= i32(Ants.size.y));
                      } else {
                        v_66 = true;
                      }
                      if (v_66) {
                        v_64 = 0u;
                        break;
                      }
                      let v_67 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_63, v_56, 0i).xy, 0i) * 255.0f)));
                      v_64 = (((v_67.x | (v_67.y << 8u)) | (v_67.z << 16u)) | (v_67.w << 24u));
                    }
                  }
                  v_62 = (v_61 | (v_64 << (bitcast<u32>((32i - v_55)) & 31u)));
                } else {
                  v_62 = v_61;
                }
                if (((v_62 & ((1u << (bitcast<u32>(v_46) & 31u)) - 1u)) != 0u)) {
                  v_48 = true;
                  v_49 = true;
                  break;
                }
                continue;
              } else {
                v_48 = false;
                v_49 = false;
                break;
              }

              continuing {
                v_50 = (v_51 + 1i);
              }
            }
          }
          let v_68 = v_49;
          let v_69 = v_48;
          if (v_68) {
            v_44 = v_69;
            break;
          }
          v_44 = false;
        }
      }
      let v_70 = v_44;
      var v_71 : bool;
      switch(0u) {
        default: {
          var v_72 : i32;
          if (v_42) {
            v_72 = i32(round((1.0f / v_41)));
          } else {
            v_72 = 1i;
          }
          let v_73 = v_72;
          let v_74 = ((vec2<i32>(floor(((v_3 + vec2<f32>(0.5f, -0.5f)) / v_40))) * vec2<i32>(v_73, v_73)) - v_39);
          var v_75 : bool;
          var v_76 : bool;
          {
            var v_77 : i32;
            v_77 = 0i;
            loop {
              let v_78 = v_77;
              if ((v_78 < v_73)) {
                let v_79 = (v_74 + vec2<i32>(0i, v_78));
                let v_80 = v_79.x;
                let v_81 = (v_80 >> bitcast<u32>(5i));
                let v_82 = (v_80 & 31i);
                let v_83 = v_79.y;
                var v_84 : u32;
                switch(0u) {
                  default: {
                    var v_85 : bool;
                    if (!(any((vec2<i32>(v_81, v_83) < vec2<i32>())))) {
                      v_85 = ((v_81 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_85 = true;
                    }
                    var v_86 : bool;
                    if (!(v_85)) {
                      v_86 = (v_83 >= i32(Ants.size.y));
                    } else {
                      v_86 = true;
                    }
                    if (v_86) {
                      v_84 = 0u;
                      break;
                    }
                    let v_87 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_81, v_83, 0i).xy, 0i) * 255.0f)));
                    v_84 = (((v_87.x | (v_87.y << 8u)) | (v_87.z << 16u)) | (v_87.w << 24u));
                  }
                }
                let v_88 = (v_84 >> (bitcast<u32>(v_82) & 31u));
                var v_89 : u32;
                if (((v_82 + v_73) > 32i)) {
                  let v_90 = (v_81 + 1i);
                  var v_91 : u32;
                  switch(0u) {
                    default: {
                      var v_92 : bool;
                      if (!(any((vec2<i32>(v_90, v_83) < vec2<i32>())))) {
                        v_92 = ((v_90 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_92 = true;
                      }
                      var v_93 : bool;
                      if (!(v_92)) {
                        v_93 = (v_83 >= i32(Ants.size.y));
                      } else {
                        v_93 = true;
                      }
                      if (v_93) {
                        v_91 = 0u;
                        break;
                      }
                      let v_94 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_90, v_83, 0i).xy, 0i) * 255.0f)));
                      v_91 = (((v_94.x | (v_94.y << 8u)) | (v_94.z << 16u)) | (v_94.w << 24u));
                    }
                  }
                  v_89 = (v_88 | (v_91 << (bitcast<u32>((32i - v_82)) & 31u)));
                } else {
                  v_89 = v_88;
                }
                if (((v_89 & ((1u << (bitcast<u32>(v_73) & 31u)) - 1u)) != 0u)) {
                  v_75 = true;
                  v_76 = true;
                  break;
                }
                continue;
              } else {
                v_75 = false;
                v_76 = false;
                break;
              }

              continuing {
                v_77 = (v_78 + 1i);
              }
            }
          }
          let v_95 = v_76;
          let v_96 = v_75;
          if (v_95) {
            v_71 = v_96;
            break;
          }
          v_71 = false;
        }
      }
      let v_97 = v_71;
      var v_98 : bool;
      if ((v_43 == v_70)) {
        v_98 = (v_43 == v_97);
      } else {
        v_98 = false;
      }
      if (v_98) {
        v_2 = vec4<f32>();
        break;
      }
      let v_99 = ((floor(v_1.x) + floor(v_1.y)) + Ants.phase);
      var v_100 : vec4<f32>;
      if (((v_99 - (8.0f * floor((v_99 * 0.125f)))) < 4.0f)) {
        v_100 = Ants.dark;
      } else {
        v_100 = Ants.light;
      }
      v_2 = v_100;
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_101 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_101);
  return v;
}
