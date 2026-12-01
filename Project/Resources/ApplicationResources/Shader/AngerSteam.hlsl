//カメラの方を向いた箱の前と後ろの面に、怒ったボスの頭から立ちのぼる白い湯気を描く
//params[0].xは湯気の強さで、0で見えない
//params[0].yは板ごとに湯気の形をずらす値
//params[0].zは段階が上がった瞬間のプンプンで、1から0へ減る

static const float kRiseSpeed = 0.55f; //湯気が上へ流れる速さ
static const float kSwaySpeed = 1.7f; //湯気がゆらゆら横にゆれる速さ
static const float kSwayWidth = 0.08f; //横ゆれの幅
static const float kPlumeWidth = 0.22f; //根元の湯気の太さ
static const float kPlumeSpread = 0.3f; //上へ行くほど広がる量
static const float kPuffSpeed = 3.0f; //プンプンで上へ吹き出す速さ
static const float3 kSteamColor = float3(1.0f, 0.97f, 0.97f); //湯気の白
static const float3 kSteamShade = float3(0.86f, 0.82f, 0.9f); //湯気のかげ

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

//細かさを変えて重ねたもくもく
float SteamCloud(float2 p)
{
    float sum = 0.0f;
    float amplitude = 0.55f;
    for (int i = 0; i < 4; ++i)
    {
        sum += SteamNoise(p) * amplitude;
        p *= 2.1f;
        amplitude *= 0.5f;
    }
    return sum;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
    float seed = input.params[0].y;
    float puff = saturate(input.params[0].z);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //下のまん中から上へ広がりながらゆらゆら立ちのぼる柱
    float2 uv = input.uv;
    float height = uv.y;
    float sway = sin(input.time * kSwaySpeed + height * 4.0f + seed * 3.0f) * kSwayWidth * height;
    float width = kPlumeWidth + kPlumeSpread * height;
    float side = abs(uv.x - 0.5f - sway) / width;
    float plume = saturate(1.0f - side * side);

    //上へ流れるもくもくで形をくずす
    float rise = input.time * (kRiseSpeed + puff * kPuffSpeed);
    float cloud = SteamCloud(float2(uv.x * 3.0f + seed * 7.0f, height * 2.5f - rise));

    //根元はうすく出て、上ほど消えていき、強い怒りほど高くまで届く
    float top = lerp(0.45f, 1.0f, saturate(strength + puff * 0.5f));
    float fadeIn = smoothstep(0.0f, 0.15f, height);
    float fadeOut = 1.0f - smoothstep(top * 0.5f, top, height);
    float density = plume * fadeIn * fadeOut * smoothstep(0.25f, 0.75f, cloud);
    float alpha = saturate(density * (strength * 0.9f + puff * 0.6f));
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    output.color = lerp(kSteamShade, kSteamColor, saturate(cloud * 1.2f));
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.35f;
}
