//カメラの方を向いた箱の前と後ろの面に、なだれ落ちる積み木が引く土煙のもくもく1つを描く
//いくつかの丸いもくもくを重ねて、上から光が当たったように立体に見せ、最後はふちから欠けて消える
//params[0].xは土煙の濃さ
//params[0].yは土煙ごとに形をずらす値
//params[0].zは出てから消えるまでの進み具合で、0で出た所、1で消える

static const int kPuffCount = 7; //重ねるもくもくの数
static const float kLumpScale = 2.5f; //もくもくのふちのでこぼこの細かさ
static const float kLumpDepth = 0.18f; //もくもくのふちのでこぼこの深さ
static const float kSwirlSpeed = 0.6f; //もくもくがうねる速さ
static const float kSoftEdge = 0.18f; //もくもくのふちのぼかし
static const float kBoardEdge = 0.2f; //板のふちで四角く切れないように、板のふちからうすくする幅
static const float kFadeIn = 0.06f; //出てから濃くなりきるまでの割合
static const float kEatStart = 0.35f; //ふちから欠け始める進み具合
static const float3 kLightDirection = float3(-0.35f, 0.8f, 0.5f); //もくもくに当たる光の向き
static const float3 kDustLight = float3(0.96f, 0.89f, 0.78f); //光が当たる明るい砂色
static const float3 kDustShade = float3(0.58f, 0.47f, 0.4f); //かげの茶色
static const float3 kDustCore = float3(0.45f, 0.36f, 0.31f); //出たばかりの濃い土の色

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
float DustHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float DustNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = DustHash(i);
    float b = DustHash(i + float2(1.0f, 0.0f));
    float c = DustHash(i + float2(0.0f, 1.0f));
    float d = DustHash(i + float2(1.0f, 1.0f));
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

    //ふちのでこぼこ
    float2 centered = input.uv * 2.0f - 1.0f;
    float swirl = input.time * kSwirlSpeed + seed * 5.0f;
    float lumps = DustNoise(centered * kLumpScale + float2(seed * 3.1f, swirl)) * 0.6f
        + DustNoise(centered * kLumpScale * 2.3f - float2(swirl, seed)) * 0.4f;

    //出たあとほど広がって、欠けて消えていく
    float spread = 0.65f + 0.35f * life;
    float eat = smoothstep(kEatStart, 1.0f, life) * 0.85f;

    //丸いもくもくを重ねて、いちばん濃い所のふくらみの向きから光の当たり方を決める
    float density = 0.0f;
    float3 normal = float3(0.0f, 0.0f, 1.0f);
    [unroll]
    for (int i = 0; i < kPuffCount; ++i)
    {
        float index = float(i);
        float2 key = float2(index * 1.7f + seed, seed * 0.37f + index);
        float2 center;
        center.x = (DustHash(key) - 0.5f) * 1.0f * spread;
        center.y = (DustHash(key + 3.1f) - 0.5f) * 0.8f * spread;
        float radius = lerp(0.34f, 0.46f, DustHash(key + 7.3f)) * spread;
        float2 offset = (centered - center) / radius;
        float inside = 1.0f - dot(offset, offset);
        if (inside > density)
        {
            density = inside;
            normal = normalize(float3(offset, sqrt(saturate(inside)) + 0.2f));
        }
    }

    //でこぼこで削ってふちを作り、時間がたつほど削る量を増やして欠けさせる
    float shape = density + (lumps - 0.5f) * kLumpDepth * 2.0f - eat;
    float body = smoothstep(0.0f, kSoftEdge, shape);
    float2 edge = 1.0f - abs(centered);
    body *= smoothstep(0.0f, kBoardEdge, min(edge.x, edge.y));
    float fade = smoothstep(0.0f, kFadeIn, life);
    float alpha = saturate(body * fade * strength);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    //光の当たる上が明るく、下と出たばかりの所は濃い土の色
    float light = saturate(dot(normal, normalize(kLightDirection)) * 0.75f + 0.25f + (lumps - 0.5f) * 0.25f);
    float3 color = lerp(kDustShade, kDustLight, light);
    color = lerp(kDustCore, color, saturate(life * 3.0f + 0.25f + centered.y * 0.3f));
    output.color = color;
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.35f;
}
