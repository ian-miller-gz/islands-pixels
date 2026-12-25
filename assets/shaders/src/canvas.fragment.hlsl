
Texture2D<float4> Picture : register(t0, space2);
SamplerState PictureSampler : register(s0, space2);

cbuffer Canvas : register(b0, space3) {
  float2 corner;
  float scale;
  float square;
  float4 checker;
  float2 size;
  float level;
  float flags;
  float2 origin;
  float2 other;
  float4 grid;
  float2 strengths;
  float part;
  float spare;
  float4 light;
  float4 dark;
};

static const uint CHECKERED = 1u;
static const uint PIXELLED = 2u;
static const uint CELLED = 4u;
static const float3 LIGHTNESS = float3(0.2126, 0.7152, 0.0722);

bool flagged(uint flag) { return (uint(flags) & flag) != 0u; }

float4 between(float4 near, float4 far) {
  float alpha = lerp(near.a, far.a, part);
  float3 sum = lerp(near.rgb * near.a, far.rgb * far.a, part);
  return float4(sum / max(alpha, 1e-6), alpha);
}

float4 drawn(float2 place) {
  float span = float(1u << uint(level));
  float2 texel = floor(place / (scale * span));
  float2 sides = ceil(size / span);
  if (any(texel < 0.0) || any(texel >= sides)) return float4(0, 0, 0, 0);
  float4 near = Picture.Load(int3(int2(origin + texel), 0));
  if (part <= 0.0) return near;
  return between(near, Picture.Load(int3(int2(other + texel), 0)));
}

float3 ground(float2 place) {
  float2 cell = floor(place / square);
  float odd = cell.x + cell.y - 2.0 * floor((cell.x + cell.y) * 0.5);
  return odd > 0.5 ? dark.rgb : light.rgb;
}

bool ruled(float2 place, float2 cell, float2 first) {
  bool2 other = floor((place - first) / cell) !=
                floor((place - 1.0 - first) / cell);
  return any(and(other, place >= 1.0));
}

float strength(float2 place) {
  if (any(place < 0.0) || any(place >= size * scale)) return 0.0;
  if (flagged(CELLED) && ruled(place, grid.xy, grid.zw)) return strengths.y;
  if (flagged(PIXELLED) && ruled(place, float2(scale, scale), float2(0, 0)))
    return strengths.x;
  return 0.0;
}

float3 lined(float3 colour, float2 place) {
  float ink = dot(colour, LIGHTNESS) < 0.5 ? 1.0 : 0.0;
  return lerp(colour, float3(ink, ink, ink), strength(place));
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 place = position.xy - corner;
  float4 colour = drawn(place);
  float2 within = position.xy - checker.xy;
  bool beneath = flagged(CHECKERED) && all(within >= 0.0) &&
                 all(within < checker.zw);
  if (!beneath) return colour;
  return float4(lined(lerp(ground(place), colour.rgb, colour.a), place), 1.0);
}
