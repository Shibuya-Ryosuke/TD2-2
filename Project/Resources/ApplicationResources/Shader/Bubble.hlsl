//カメラの方を向いた板に、まるい玉に見えるシャボン玉を1つ描く
//板の中の位置から球の面の向きを作り、ふちほど濃く光る膜と、向きと膜の厚さで変わる虹色と、窓の形の映りこみで立体に見せる
//割れるときは、膜が切れ切れの輪になって広がりながら消える
//params[0].xはシャボン玉の濃さ
//params[0].yは割れる進み具合で、0で割れていない、1で消えきる
//params[0].zはシャボン玉ごとに虹色と膜のうねりをずらす値

static const float kRadius = 0.86f; //シャボン玉の半径
static const float kSoftEdge = 0.025f; //外のふちのぼかし
static const float kCenterAlpha = 0.06f; //まん中の、正面を向いた膜の濃さ
static const float kEdgeAlpha = 0.85f; //ふちの、横を向いた膜の濃さ
static const float kFresnelPower = 2.6f; //ふちへ向けて濃くなっていく強さ
static const float kFilmScale = 2.2f; //膜の厚さで虹色が何周するか
static const float kFilmSwirl = 0.35f; //膜の厚さのうねりの強さ
static const float kFilmSpeed = 0.5f; //膜のうねりが流れる速さ
static const float kRainbowSaturation = 0.6f; //虹色の鮮やかさ
static const float2 kWindowCenter = float2(-0.36f, 0.38f); //左上の窓の映りこみのまん中
static const float2 kWindowSize = float2(0.17f, 0.13f); //窓の映りこみの縦横の半分
static const float kWindowTilt = 0.6f; //窓の映りこみを球に沿ってかたむける量
static const float2 kGlintCenter = float2(0.42f, -0.44f); //右下の小さい映りこみのまん中
static const float kGlintRadius = 0.08f; //右下の小さい映りこみの半径
static const float kHorizonHeight = -0.18f; //下半分に映る地面のさかいめの高さ
static const float3 kSkyTint = float3(0.95f, 0.98f, 1.0f); //上半分に映る空の色
static const float3 kGroundTint = float3(0.85f, 0.72f, 0.9f); //下半分に映る地面の色
static const float kPopGrow = 0.3f; //割れたときにふちが広がる量
static const float kPopPieces = 10.0f; //割れたときのふちの切れ目の数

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
    float2 onBall = board / radius;
    float reach = length(onBall);
    float inside = 1.0f - smoothstep(1.0f - kSoftEdge, 1.0f + kSoftEdge, reach);

    //板の中の位置から、手前へふくらんだ球の面の向きを作る
    float3 facing = float3(onBall, sqrt(saturate(1.0f - reach * reach)));
    float rim = pow(1.0f - facing.z, kFresnelPower);

    //膜の厚さを、面の向きと時間でうねらせて、厚さで変わる虹色にする
    float swirl = sin(facing.x * 5.0f + seed * 4.0f + input.time * kFilmSpeed) * cos(facing.y * 4.0f - input.time * kFilmSpeed * 0.7f);
    float thickness = facing.z * kFilmScale + swirl * kFilmSwirl + seed;
    float3 film = BubbleRainbow(thickness);

    //上半分には空、下半分には地面がさかさに映ったように、うっすら色をつける
    float horizon = smoothstep(kHorizonHeight - 0.08f, kHorizonHeight + 0.08f, facing.y);
    float3 mirror = lerp(kGroundTint, kSkyTint, horizon);
    float3 color = film * mirror;

    //左上に、球に沿って少しゆがんだ窓の映りこみと、右下に小さい光
    float2 window = onBall - kWindowCenter;
    window.x += window.y * kWindowTilt * onBall.x;
    float2 windowEdge = abs(window) - kWindowSize;
    float windowShape = length(max(windowEdge, 0.0f)) + min(max(windowEdge.x, windowEdge.y), 0.0f);
    float shine = smoothstep(0.08f, -0.04f, windowShape);
    shine += smoothstep(kGlintRadius, kGlintRadius * 0.3f, length(onBall - kGlintCenter)) * 0.8f;
    shine = saturate(shine);

    //割れたら、ふちを切れ切れにして、まん中の膜から先に消す
    float angle = atan2(board.y, board.x);
    float pieces = step(0.35f + 0.5f * burst, frac(angle / 6.28318f * kPopPieces + seed * 3.0f));
    float burstKeep = lerp(1.0f, pieces * step(0.8f, reach), step(0.001f, burst)) * (1.0f - burst);

    float filmAlpha = lerp(kCenterAlpha, kEdgeAlpha, rim);
    float alpha = saturate(filmAlpha + shine) * inside * burstKeep * strength;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    color = lerp(color, float3(1.0f, 1.0f, 1.0f), shine);
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = color * 0.25f;
}
