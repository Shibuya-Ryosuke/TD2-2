//カメラの方を向いた細長い箱の前と後ろの面に、崩れたお城からこぼれる砂の流れを描く
//params[0].xは砂の濃さ
//params[0].yは板ごとに模様をずらす値
//params[0].zは出てから消えるまでの進み具合で、0で出た所、1で消える
//params[1].xは0なら落ちる積み木の上へのびる尾で、上ほどうすれて消え、1なら上から流れ落ちる筋で、上から下へのびていって最後はとぎれて消える

static const float kGrainScale = 9.0f; //砂つぶの横の細かさ
static const float kGrainLength = 60.0f; //砂つぶの縦の細かさ
static const float kGrainSpeed = 3.0f; //砂つぶが下へ流れる速さ
static const float kCoreWidth = 0.28f; //流れのまん中の濃い所の幅で、板の幅の半分に対する割合
static const float kEdgeWidth = 0.5f; //流れのふちがぼけて消える所
static const float kWaveScale = 2.5f; //流れの幅がゆらゆらする細かさ
static const float kWaveDepth = 0.12f; //流れの幅がゆらゆらする深さ
static const float3 kSandLight = float3(0.94f, 0.86f, 0.72f); //砂の明るい色
static const float3 kSandDark = float3(0.7f, 0.58f, 0.46f); //砂のかげの色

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
float SandHash(float2 p)
{
    return frac(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5453f);
}

//なめらかにつながる乱数
float SandNoise(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    float a = SandHash(i);
    float b = SandHash(i + float2(1.0f, 0.0f));
    float c = SandHash(i + float2(0.0f, 1.0f));
    float d = SandHash(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float strength = saturate(input.params[0].x);
    float seed = input.params[0].y;
    float life = saturate(input.params[0].z);
    float isStream = step(0.5f, input.params[1].x);
#ifdef MODEL_STAGE_PS
    clip(input.uv.x + 5.0f);
#endif

    //uは横、vは下が0で上が1。流れの幅を縦にゆらゆらさせて、まん中が濃くふちがぼける帯にする
    float u = input.uv.x * 2.0f - 1.0f;
    float v = input.uv.y;
    float wave = (SandNoise(float2(v * kWaveScale + seed, seed)) - 0.5f) * kWaveDepth * 2.0f;
    float side = abs(u + wave);
    float band = 1.0f - smoothstep(kCoreWidth, kEdgeWidth + kCoreWidth, side);

    //下へ流れる砂つぶ
    float flow = input.time * kGrainSpeed + seed * 7.0f;
    float grain = SandNoise(float2(u * kGrainScale + seed, v * kGrainLength + flow));
    float fine = SandHash(floor(float2(u * kGrainScale * 2.0f, v * kGrainLength * 1.5f + flow * 4.0f)));
    float sand = saturate(grain * 0.7f + fine * 0.5f - 0.15f);

    //尾は積み木のある下で濃く上ほどうすれる。筋は上から下へのびていき、終わりは上からとぎれていく
    float trailShape = pow(saturate(1.0f - v), 1.4f);
    float streamGrow = smoothstep(1.0f - life * 2.5f - 0.1f, 1.0f - life * 2.5f, v);
    float streamCut = 1.0f - smoothstep(1.0f - (life - 0.55f) * 2.2f - 0.1f, 1.0f - (life - 0.55f) * 2.2f, v);
    float streamShape = streamGrow * lerp(1.0f, streamCut, step(0.55f, life)) * (0.6f + 0.4f * smoothstep(0.0f, 0.3f, v));
    float shape = lerp(trailShape, streamShape, isStream);

    //出たときにふわっと濃くなって、最後はうすれて消える
    float fade = smoothstep(0.0f, 0.08f, life) * (1.0f - smoothstep(0.8f, 1.0f, life));
    float alpha = saturate(band * shape * sand * fade * strength * 1.6f);
#ifdef MODEL_STAGE_PS
    clip(alpha - 0.01f);
#endif

    output.color = lerp(kSandDark, kSandLight, grain);
    output.alpha = alpha;
    output.enableLighting = false;
    output.emissive = output.color * 0.3f;
}
