//カメラの方を向いた板に、虹色に光るシャボン玉を1つ描く
//中はほとんどすけて、ふちだけ虹色にうっすら光り、左上に白い光が入る。割れるときは、ふちが切れ切れの輪になって広がりながら消える
//params[0].xはシャボン玉の濃さ
//params[0].yは割れる進み具合で、0で割れていない、1で消えきる
//params[0].zはシャボン玉ごとに虹色をずらす値

static const float kRadius = 0.82f; //シャボン玉の半径
static const float kRimWidth = 0.16f; //虹色のふちの太さ
static const float kSoftEdge = 0.03f; //外のふちのぼかし
static const float kFillAlpha = 0.12f; //中のうっすらした濃さ
static const float kRimAlpha = 0.75f; //ふちのいちばん濃い所
static const float kHueSpeed = 0.12f; //虹色が流れる速さ
static const float kRainbowSaturation = 0.55f; //虹色の鮮やかさ
static const float2 kShineCenter = float2(-0.36f, 0.4f); //白い光のまん中
static const float kShineRadius = 0.16f; //白い光の半径
static const float2 kDotCenter = float2(0.4f, -0.42f); //右下の小さい光のまん中
static const float kDotRadius = 0.06f; //右下の小さい光の半径
static const float kPopGrow = 0.35f; //割れたときにふちが広がる量
static const float kPopPieces = 9.0f; //割れたときのふちの切れ目の数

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

//色相から、白へ寄せたパステルの虹色
float3 BubbleRainbow(float hue)
{
    float3 wave = saturate(abs(frac(hue + float3(0.0f, 0.667f, 0.333f)) * 6.0f - 3.0f) - 1.0f);
    return lerp(float3(1.0f, 1.0f, 1.0f), wave, kRainbowSaturation);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
    float burst = saturate(input.params[0].y);
    float seed = input.params[0].z;
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    float2 board = input.uv * 2.0f - 1.0f;
    float radius = kRadius * (1.0f + kPopGrow * burst);
    float reach = length(board);
    float angle = atan2(board.y, board.x);

    //ふちの虹色の帯と、中のうっすらした膜
    float outside = smoothstep(radius - kSoftEdge, radius + kSoftEdge, reach);
    float rim = smoothstep(radius - kRimWidth, radius, reach) * (1.0f - outside);
    float fill = (1.0f - outside) * kFillAlpha * (1.0f - burst);

    //割れたら、ふちを切れ切れにして、だんだん細く消していく
    float pieces = step(0.35f + 0.5f * burst, frac(angle / 6.28318f * kPopPieces + seed * 3.0f));
    rim *= lerp(1.0f, pieces, step(0.001f, burst)) * (1.0f - burst);

    float hue = angle / 6.28318f + reach * 0.5f + seed + input.time * kHueSpeed;
    float3 rainbow = BubbleRainbow(hue);

    //左上の白い光と、右下の小さい光。割れたら消す
    float shine = smoothstep(kShineRadius, kShineRadius * 0.4f, length(board - kShineCenter));
    shine += smoothstep(kDotRadius, kDotRadius * 0.3f, length(board - kDotCenter));
    shine = saturate(shine) * (1.0f - outside) * (1.0f - burst);

    float alpha = saturate(rim * kRimAlpha + fill + shine) * strength;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    float3 color = lerp(rainbow, float3(1.0f, 1.0f, 1.0f), saturate(shine));
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * 0.3f;
}
