
Texture2D<float4> Plate : register(t0, space2);
SamplerState PlateSampler : register(s0, space2);

cbuffer Placed : register(b0, space3) {
  float4 from;
  float4 to;
  float strength;
  float square;
  float smoothed;
  float spare;
  float4 light;
  float4 dark;
};

float4 texel(float2 place) {
  float2 last = from.xy + max(from.zw, 1.0) - 1.0;
  return Plate.Load(int3(int2(clamp(floor(place), from.xy, last)), 0));
}

float4 weighed(float2 place, float weight) {
  float4 colour = texel(place);
  return float4(colour.rgb * colour.a, colour.a) * weight;
}

float4 blended(float2 place) {
  float2 at = floor(place - 0.5);
  float2 part = place - 0.5 - at;
  float4 sum = weighed(at, (1.0 - part.x) * (1.0 - part.y)) +
               weighed(at + float2(1, 0), part.x * (1.0 - part.y)) +
               weighed(at + float2(0, 1), (1.0 - part.x) * part.y) +
               weighed(at + float2(1, 1), part.x * part.y);
  return float4(sum.rgb / max(sum.a, 1e-6), sum.a);
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 place = position.xy - to.xy;
  if (any(place < 0.0) || any(place >= to.zw)) return float4(0, 0, 0, 0);
  float2 at = from.xy + place / to.zw * from.zw;
  float4 colour = smoothed > 0.0 ? blended(at) : texel(at);
  colour.a *= strength;
  if (square <= 0.0) return colour;
  float2 cell = floor(place / square);
  float odd = cell.x + cell.y - 2.0 * floor((cell.x + cell.y) * 0.5);
  float3 ground = odd > 0.5 ? dark.rgb : light.rgb;
  return float4(lerp(ground, colour.rgb, colour.a), 1.0);
}
