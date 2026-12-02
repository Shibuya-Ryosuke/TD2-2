//カメラの方を向いた箱の前と後ろの面に、怒ったボスから湧いてのぼる湯気の丸いもくもく1つを描く
//params[0].xは湯気の濃さ
//params[0].yは湯気ごとに形をずらす値
//params[0].zは湧いてから消えるまでの進み具合で、0で湧いた所、1で消える

static const float kSoftEdge = 0.5f; //丸のふちをぼかす幅
static const float kLumpScale = 3.0f; //もくもくのでこぼこの細かさ
static const float kLumpDepth = 0.35f; //もくもくのでこぼこでふちが欠ける深さ
static const float kSwirlSpeed = 0.8f; //もくもくがうねる速さ
static const float kFadeIn = 0.15f; //湧いてから濃くなりきるまでの割合
static const float3 kSteamColor = float3(1.0f, 0.97f, 0.97f); //湯気の白
static const float3 kSteamShade = float3(0.84f, 0.8f, 0.9f); //湯気のかげ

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

//0から1の乱数
float SteamHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float SteamNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = SteamHash(i);
    float b = SteamHash(i + float2(1.0f, 0.0f));
    float c = SteamHash(i + float2(0.0f, 1.0f));
    float d = SteamHash(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
    float seed = input.params[0].y;
    float life = saturate(input.params[0].z);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //まん中からの距離に、うねるでこぼこを足して、ふちが欠けた丸いもくもくにする
    float2 centered = input.uv * 2.0f - 1.0f;
    float swirl = input.time * kSwirlSpeed + seed * 5.0f;
    float lumps = SteamNoise(centered * kLumpScale + float2(seed * 3.1f, swirl)) * 0.6f
        + SteamNoise(centered * kLumpScale * 2.1f - float2(swirl, seed)) * 0.4f;
    float radius = length(centered) + (lumps - 0.5f) * kLumpDepth * 2.0f;
    float body = 1.0f - smoothstep(1.0f - kSoftEdge, 1.0f, radius);

    //湧くときにふわっと濃くなって、のぼりながらうすくなって消える
    float fade = smoothstep(0.0f, kFadeIn, life) * (1.0f - smoothstep(0.35f, 1.0f, life));
    float alpha = saturate(body * fade * strength * 0.85f);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    //上が明るく下が少しかげる
    float light = saturate(0.55f + centered.y * 0.35f + (lumps - 0.5f) * 0.4f);
    output.color = lerp(kSteamShade, kSteamColor, light);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.3f;
}
