
Texture2D<float4> Chosen : register(t0, space2);
SamplerState ChosenSampler : register(s0, space2);

cbuffer Ants : register(b0, space3) {
  float2 corner;
  float scale;
  float phase;
  float2 by;
  float2 size;
  float4 dark;
  float4 light;
};

static const int TEXEL = 32;
static const float STRIPE = 4.0;

uint bits(int2 at) {
  if (any(at < 0) || at.x * TEXEL >= int(size.x) || at.y >= int(size.y))
    return 0u;
  uint4 bytes = uint4(round(Chosen.Load(int3(at, 0)) * 255.0));
  return bytes.r | bytes.g << 8 | bytes.b << 16 | bytes.a << 24;
}

bool some(int2 at, int span) {
  int texel = at.x >> 5;
  int low = at.x & (TEXEL - 1);
  uint found = bits(int2(texel, at.y)) >> uint(low);
  if (low + span > TEXEL)
    found |= bits(int2(texel + 1, at.y)) << uint(TEXEL - low);
  return (found & ((1u << uint(span)) - 1u)) != 0u;
}

bool belongs(float2 place) {
  int span = scale < 1.0 ? int(round(1.0 / scale)) : 1;
  int2 first = int2(floor((place + 0.5) / max(scale, 1.0))) * span - int2(by);
  for (int row = 0; row < span; ++row)
    if (some(first + int2(0, row), span)) return true;
  return false;
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 place = floor(position.xy - corner);
  bool here = belongs(place);
  bool west = belongs(place - float2(1, 0));
  bool north = belongs(place - float2(0, 1));
  if (here == west && here == north) return float4(0, 0, 0, 0);
  float along = floor(position.x) + floor(position.y) + phase;
  float part = along - 2.0 * STRIPE * floor(along / (2.0 * STRIPE));
  return part < STRIPE ? dark : light;
}
