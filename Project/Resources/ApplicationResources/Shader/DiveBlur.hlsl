//ボスが落ちた穴へ飛びこんで落ちる間に、まん中の丸だけくっきり残して外ほど強くぼかす
//params[0].xは強さ、params[0].yzはくっきり残す丸の中心、params[0].wはいちばんぼかすときの広さ
//params[1].xはくっきり残す丸の半径、params[1].yはぼけきるまでの幅で、長さは画面の縦を1とする

static const int kRingCount = 3; //色を拾う輪の数
static const int kTapsPerRing = 8; //1つの輪で色を拾う数
static const float kGoldenAngle = 2.39996f; //拾う向きを輪ごとにずらす角度

float4 PostEffect(PostEffectInput input)
{
    float strength = input.params[0].x;
    float4 scene = SampleScene(input.uv);
    if (strength <= 0.001f)
    {
        return scene;
    }

    //画面の縦を1とした長さで、まん中からどれだけ離れているか
    float aspect = input.screenSize.x / input.screenSize.y;
    float2 fromCenter = input.uv - input.params[0].yz;
    fromCenter.x *= aspect;
    float away = length(fromCenter);
    float blend = smoothstep(input.params[1].x, input.params[1].x + input.params[1].y, away) * strength;
    if (blend <= 0.001f)
    {
        return scene;
    }

    //外ほど広くまわりの色を拾って混ぜる
    float radius = input.params[0].w * blend;
    float3 color = scene.rgb;
    float weight = 1.0f;
    [unroll]
    for (int ring = 1; ring <= kRingCount; ++ring)
    {
        float ringRadius = radius * float(ring) / float(kRingCount);
        [unroll]
        for (int tap = 0; tap < kTapsPerRing; ++tap)
        {
            float angle = (float(tap) / float(kTapsPerRing)) * 6.28318f + float(ring) * kGoldenAngle;
            float2 offset = float2(cos(angle) / aspect, sin(angle)) * ringRadius;
            color += SampleScene(input.uv + offset).rgb;
            weight += 1.0f;
        }
    }
    color /= weight;
    return float4(color, scene.a);
}
