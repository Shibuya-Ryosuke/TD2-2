//ゲームオーバーの足場の雲で、ライトと影を受けて上の面のもこもこが見え、積み木の影が落ちる
//上はほんのり白、下と横は空の色の影にして、光の当たらない所も暗くなりすぎないように少しだけ自分で光る

static const float3 kCloudTop = float3(0.8f, 0.78f, 0.86f); //上の面の、まぶしくないくらいの白
static const float3 kCloudShadow = float3(0.6f, 0.57f, 0.76f); //下と横の面のラベンダー
static const float kShadowStart = 0.2f; //上下の向きのうち影が始まる所
static const float kShadowEnd = 0.9f; //上下の向きのうち白になる所
static const float kSelfGlow = 0.12f; //ライトとは別に自分で光る割合で、大きいほどもやっとする

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float up = saturate(input.normal.y * 0.5f + 0.5f);
    float3 color = lerp(kCloudShadow, kCloudTop, smoothstep(kShadowStart, kShadowEnd, up));
    output.color = color;
    output.emissive = color * kSelfGlow;
    output.specular = float3(0.0f, 0.0f, 0.0f);
}
