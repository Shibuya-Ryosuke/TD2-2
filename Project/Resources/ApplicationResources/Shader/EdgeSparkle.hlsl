//叩いたときに画面のふちがパステルの虹色にふわっと光り、ふちにキラキラがまたたいて、光の帯が内側へ寄せてくる
//params[0].xは強さで、0で何もしない
//params[0].yは光り始めてからの秒数
//params[0].zは色相で、マイナスなら画面をぐるっと一周する虹色
//params[0].wは盛り上がりで、1発ごとに大きくなり、キラキラが大きく多くなる

static const float kGlowStart = 0.5f; //ここから外へ光がにじむ
static const float kGlowAmount = 0.75f; //にじむ光の明るさ
static const float kHueAround = 0.25f; //色相を決めたとき、画面を一周する間に色相が変わる量
static const float kHueDrift = 0.35f; //1秒に色相が流れる量
static const float kPastelSaturation = 0.45f; //パステルの鮮やかさ
static const float kSparkleCell = 0.07f; //キラキラを1つ置くマスの大きさで、画面の高さに対する割合
static const float kSparkleStart = 0.45f; //ここから外にキラキラを出す
static const float kSparkleSize = 0.32f; //マスに対するキラキラの大きさ
static const float kSparkleSpeed = 9.0f; //キラキラがまたたく速さ
static const float kSparkleAmount = 1.2f; //キラキラの明るさ
static const float kWaveSpeed = 1.6f; //光の帯が内側へ寄せる速さ
static const float kWaveWidth = 0.08f; //光の帯の太さ
static const float kWaveAmount = 0.5f; //光の帯の明るさ

//0から1の色相をパステルの色にする
float3 EdgePastel(float hue)
{
    float h = frac(hue);
    float3 rgb = saturate(float3(abs(h * 6.0f - 3.0f) - 1.0f, 2.0f - abs(h * 6.0f - 2.0f), 2.0f - abs(h * 6.0f - 4.0f)));
    return (1.0f - kPastelSaturation) + kPastelSaturation * rgb;
}

//マスの番号から0から1の乱数を2つ
float2 EdgeHash(float2 cell)
{
    float2 q = float2(dot(cell, float2(127.1f, 311.7f)), dot(cell, float2(269.5f, 183.3f)));
    return frac(sin(q) * 43758.5453f);
}

//4つのとがりのキラキラの明るさで、pはキラキラの大きさで1になる
float EdgeSparkleShape(float2 p)
{
    float2 a = abs(p);
    return saturate(1.0f - (sqrt(a.x) + sqrt(a.y)));
}

float4 PostEffect(PostEffectInput input)
{
    float strength = input.params[0].x;
    float elapsed = input.params[0].y;
    float hue = input.params[0].z;
    float power = input.params[0].w;
    float4 scene = SampleScene(input.uv);
    if (strength <= 0.001f)
    {
        return scene;
    }

    //四隅が1になる、まん中からの近さと、まん中から見た向き
    float aspect = input.screenSize.x / input.screenSize.y;
    float2 fromCenter = (input.uv - 0.5f) * float2(aspect, 1.0f);
    float radius = length(fromCenter) / length(float2(aspect, 1.0f) * 0.5f);
    float around = atan2(fromCenter.y, fromCenter.x) / 6.28318f + 0.5f;

    //色相を決めたときはそのあたりで少しずつ変え、マイナスなら一周の虹色にする
    float pixelHue = around + input.time * kHueDrift;
    if (hue >= 0.0f)
    {
        pixelHue = hue + (around - 0.5f) * kHueAround + input.time * kHueDrift * 0.3f;
    }
    float3 tint = EdgePastel(pixelHue);

    //ふちへにじむ光
    float glow = pow(smoothstep(kGlowStart, 1.1f, radius), 1.5f) * strength * kGlowAmount;

    //外から内へ寄せる光の帯
    float waveAt = 1.1f - elapsed * kWaveSpeed;
    float wave = exp(-pow((radius - waveAt) / kWaveWidth, 2.0f)) * strength * kWaveAmount;

    //ふちのマスごとに置いたキラキラが、ばらばらにまたたく
    float2 grid = input.uv * float2(aspect, 1.0f) / kSparkleCell;
    float2 cell = floor(grid);
    float2 random = EdgeHash(cell);
    float2 center = cell + 0.2f + random * 0.6f;
    float twinkle = pow(saturate(sin(input.time * kSparkleSpeed + random.x * 6.28318f)), 3.0f);
    float size = kSparkleSize * (0.6f + 0.4f * power) * (0.5f + random.y);
    float sparkle = EdgeSparkleShape((grid - center) / size) * twinkle;
    sparkle *= smoothstep(kSparkleStart, 0.9f, radius) * step(1.0f - power * 0.8f - 0.2f, random.y);
    sparkle *= strength * kSparkleAmount;

    //スクリーンのように明るさを重ねる
    float3 light = tint * (glow + wave) + lerp(tint, float3(1.0f, 1.0f, 1.0f), 0.5f) * sparkle;
    float3 color = scene.rgb + light * (1.0f - scene.rgb * 0.5f);
    return float4(saturate(color), scene.a);
}
