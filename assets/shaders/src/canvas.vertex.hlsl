
float4 main(uint corner : SV_VertexID) : SV_Position {
  float2 place = float2(corner == 1 ? 3.0 : -1.0, corner == 2 ? 3.0 : -1.0);
  return float4(place, 0.0, 1.0);
}
