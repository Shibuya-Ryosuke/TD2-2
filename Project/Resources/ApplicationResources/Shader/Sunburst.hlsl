//カメラの方を向いた板に、まん中から外へ広がるピンクと白の放射しましまを回して描く
//アニメの決めの場面の背景みたいに、まん中はやわらかく明るく、ふちへ向けてうすく消える
//params[0].xは濃さ

static const float kRayCount = 14.0f; //しましまの本数
static const float kSpinSpeed = 0.35f; //1秒に回るラジアン
static const float kRaySoftness = 0.04f; //しましまのさかいめのぼかし
static const float3 kPinkColor = float3(1.0f, 0.62f, 0.82f); //しましまのピンク
static const float3 kWhiteColor = float3(1.0f, 0.93f, 0.97f); //しましまの白
static const float3 kCenterColor = float3(1.0f, 0.98f, 1.0f); //まん中の明るい光
static const float kCenterRadius = 0.22f; //まん中の明るい光の広さ
static const float kFadeStart = 0.55f; //ここから外へうすくしていく
static const float kFadeEnd = 1.0f; //ここで消えきる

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
    float strength = saturate(input.params[0].x);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif
    float2 board = input.uv * 2.0f - 1.0f;
    float reach = length(board);
    float angle = atan2(board.y, board.x) + input.time * kSpinSpeed;

    //角度でピンクと白を交互にして、さかいめを少しぼかす
    float wave = sin(angle * kRayCount);
    float stripe = smoothstep(-kRaySoftness * kRayCount, kRaySoftness * kRayCount, wave);
    float3 color = lerp(kWhiteColor, kPinkColor, stripe);

    //まん中はやわらかい白い光で、ふちへ向けてうすく消す
    float center = 1.0f - smoothstep(0.0f, kCenterRadius, reach);
    color = lerp(color, kCenterColor, center);
    float edge = 1.0f - smoothstep(kFadeStart, kFadeEnd, reach);
    float alpha = edge * strength;
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
}
