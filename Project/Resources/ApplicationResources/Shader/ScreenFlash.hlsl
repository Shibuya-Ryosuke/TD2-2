//画面全体をまっ白に光らせて、まん中から外へ光がひろがって消える
//params[0].xは強さで、1でほとんどまっ白
//params[0].yは光り始めてからの秒数

static const float3 kFlashColor = float3(1.0f, 0.97f, 0.99f); //ほんのりピンクの白
static const float3 kAfterColor = float3(1.0f, 0.75f, 0.88f); //消えていくときに残るピンク
static const float kEdgeKeep = 0.25f; //消えていくとき画面のふちに残す割合
static const float kSpreadSpeed = 2.5f; //消えるときに光がまん中から外へ抜ける速さ

float4 PostEffect(PostEffectInput input)
{
    float strength = input.params[0].x;
    float elapsed = input.params[0].y;
    float4 scene = SampleScene(input.uv);
    if (strength <= 0.001f)
    {
        return scene;
    }

    //時間がたつほどまん中から抜けて、ふちに少し残る
    float aspect = input.screenSize.x / input.screenSize.y;
    float2 fromCenter = (input.uv - 0.5f) * float2(aspect, 1.0f);
    float radius = length(fromCenter) / length(float2(aspect, 1.0f) * 0.5f);
    float hole = smoothstep(elapsed * kSpreadSpeed - 0.3f, elapsed * kSpreadSpeed, radius);
    float amount = strength * lerp(1.0f, kEdgeKeep + (1.0f - kEdgeKeep) * hole, saturate(elapsed * 4.0f));

    float3 tint = lerp(kFlashColor, kAfterColor, saturate(elapsed * 3.0f));
    float3 color = lerp(scene.rgb, tint, saturate(amount));
    return float4(color, scene.a);
}
