//ボスのやられで画面にかけるもの。プレイヤーが喜ぶ間はまわりがピンクにふんわり光り、旗が変わる瞬間は白く光る
//params[0].xはピンクのふんわりの強さ
//params[0].zは白く光る強さ

static const float3 kPinkGlow = float3(1.0f, 0.62f, 0.85f); //ふんわりのピンク
static const float kPinkStart = 0.25f; //ここから外がピンクになる
static const float kPinkAmount = 0.55f; //ピンクの濃さ

float4 PostEffect(PostEffectInput input)
{
    float pink = input.params[0].x;
    float flash = input.params[0].z;
    float4 scene = SampleScene(input.uv);
    if (pink + flash <= 0.001f)
    {
        return scene;
    }
    float3 color = scene.rgb;

    //喜ぶ間はまわりからピンクにふんわり
    float aspect = input.screenSize.x / input.screenSize.y;
    float2 fromCenter = (input.uv - 0.5f) * float2(aspect, 1.0f);
    float pinkRim = smoothstep(kPinkStart, 0.9f, length(fromCenter));
    color = lerp(color, color * 0.6f + kPinkGlow * 0.6f, pinkRim * kPinkAmount * pink);
    color += kPinkGlow * 0.08f * pink;

    //白く光る
    color = lerp(color, float3(1.0f, 1.0f, 1.0f), saturate(flash));
    return float4(color, scene.a);
}
