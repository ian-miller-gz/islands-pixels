var<private> v : vec4<f32>;

fn main_inner(v_1 : u32) {
  v = vec4<f32>(select(-1.0f, 3.0f, (v_1 == 1u)), select(-1.0f, 3.0f, (v_1 == 2u)), 0.0f, 1.0f);
}

@vertex
fn main(@builtin(vertex_index) v_2 : u32) -> @builtin(position) vec4<f32> {
  main_inner(v_2);
  return v;
}
