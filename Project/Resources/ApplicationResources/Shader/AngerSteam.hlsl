//カメラの方を向いた箱の前と後ろの面に、怒ったボスの頭からのぼる細長いゆらゆらした湯気1つを描く
//params[0].xは湯気の濃さ
//params[0].yは湯気ごとに形をずらす値
//params[0].zは湧いてから消えるまでの進み具合で、0で湧いた所、1で消える

static const float kSoftEdge = 0.6f; //ふちをぼかす幅
static const float kThin = 1.8f; //横を細くする倍率で、大きいほど細長くなる
static const float kWaveFreq = 2.6f; //縦に並ぶくねりの細かさ
static const float kWaveAmp = 0.22f; //くねりで横にずれる量
static const float kWaveSpeed = 2.2f; //くねりが上へ流れる速さ
static const float kLumpScale = 2.6f; //もやもやのでこぼこの細かさ
static const float kLumpDepth = 0.3f; //もやもやのでこぼこでふちが欠ける深さ
static const float kRiseScroll = 0.9f; //もやもやが上へ流れる速さ
static const float kFadeIn = 0.2f; //湧いてから濃くなりきるまでの割合
static const float kTopFade = 0.55f; //上のはしをうすくする強さ
static const float3 kSteamColor = float3(1.0f, 0.98f, 0.98f); //湯気の白
static const float3 kSteamShade = float3(0.9f, 0.88f, 0.95f); //湯気のうすいかげ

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

    //縦長にして、上へ流れるくねりで横にずらし、ふちを欠けさせて、ゆらゆらした湯気の筋にする
    float2 centered = input.uv * 2.0f - 1.0f;
    float flow = input.time * kWaveSpeed + seed * 6.0f;
    centered.x += sin(centered.y * kWaveFreq - flow) * kWaveAmp * (1.0f + centered.y * 0.5f);
    centered.x *= kThin;
    float scroll = input.time * kRiseScroll + seed * 2.3f;
    float lumps = SteamNoise(centered * kLumpScale + float2(seed * 3.1f, -scroll)) * 0.6f
        + SteamNoise(centered * kLumpScale * 2.1f + float2(-seed, -scroll * 1.7f)) * 0.4f;
    float radius = length(centered) + (lumps - 0.5f) * kLumpDepth * 2.0f;
    float body = 1.0f - smoothstep(1.0f - kSoftEdge, 1.0f, radius);

    //上のはしほどうすくして、のぼって消えていくように見せる
    float top = 1.0f - saturate(centered.y) * kTopFade;

    //湧くときにふわっと出て、のぼりながらうすくなって消える
    float fade = smoothstep(0.0f, kFadeIn, life) * (1.0f - smoothstep(0.3f, 1.0f, life));
    float alpha = saturate(body * top * fade * strength);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    //ほとんど白で、もやもやのへこんだ所だけうすくかげる
    float light = saturate(0.7f + centered.y * 0.2f + (lumps - 0.5f) * 0.5f);
    output.color = lerp(kSteamShade, kSteamColor, light);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.2f;
}
