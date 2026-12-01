//カメラの方を向いた箱の前と後ろの面に、外へ広がる光の輪を描く
//params[0].xは輪の半径で、面の半分を1とした長さ
//params[0].yは輪の太さ
//params[0].zは明るさで、0で見えない
//params[0].wは色で、0で虹、1でカキーンの白っぽい金

static const float kSoftness = 0.6f; //輪のふちのぼかしの、太さに対する割合
static const float kRainbowSpin = 1.5f; //虹の色が輪にそって回る速さ
static const float3 kGoldCore = float3(1.0f, 0.98f, 0.9f); //金の輪のまん中の白
static const float3 kGoldEdge = float3(1.0f, 0.78f, 0.3f); //金の輪のふちの金

//色相から虹の色
float3 RingHue(float hue)
{
    float3 rgb = saturate(abs(frac(hue + float3(0.0f, 2.0f / 3.0f, 1.0f / 3.0f)) * 6.0f - 3.0f) - 1.0f);
    return lerp(float3(1.0f, 1.0f, 1.0f), rgb, 0.75f);
}

#define USE_CUSTOM_VERTEX
//前と後ろの面だけ面の中の位置をUVにして、ほかの面は描かない印をつける
void Vertex(inout VertexInput v, ModelInstance instance)
{
    if (abs(v.normal.z) > 0.5f)
    {
        v.texcoord = v.position.xy * 0.5f + 0.5f;
    }
    else
    {
        v.texcoord = float2(-10.0f, -10.0f);
    }
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float radius = input.params[0].x;
    float thickness = max(input.params[0].y, 0.001f);
    float brightness = input.params[0].z;
    float gold = saturate(input.params[0].w);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //輪のまん中ほど明るい
    float2 centered = (input.uv - 0.5f) * 2.0f;
    float distance = length(centered);
    float band = 1.0f - smoothstep(thickness * (1.0f - kSoftness), thickness, abs(distance - radius));
    float core = 1.0f - smoothstep(0.0f, thickness * 0.35f, abs(distance - radius));
    float alpha = saturate(band * brightness);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.003f);
#endif

    //虹は輪にそって色が回り、金は白いまん中から金のふち
    float angle = atan2(centered.y, centered.x) / 6.2831853f;
    float3 rainbow = RingHue(angle + input.time * kRainbowSpin + distance * 0.5f);
    float3 goldColor = lerp(kGoldEdge, kGoldCore, core);
    float3 color = lerp(rainbow, goldColor, gold);
    color = lerp(color, float3(1.0f, 1.0f, 1.0f), core * 0.35f);

    output.color = float3(0.0f, 0.0f, 0.0f);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * alpha;
}
