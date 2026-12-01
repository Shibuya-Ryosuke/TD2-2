//お城の面を、同じ平面の面ごとにまとめて外へはじき飛ばし、落としながら消す
//params[0].xははじけてからの秒数
//params[0].yは面が飛ぶいちばん速い速さで、モデルの長さ
//params[0].zは重力で、モデルの長さ
//params[0].wは消えきるまでの秒数
//params[1].xyzはモデルの中のお城のまん中

static const float kPinkGlowTime = 0.35f; //はじけた瞬間にピンクに光る秒数
static const float3 kPinkGlow = float3(1.0f, 0.45f, 0.75f); //はじけた瞬間の光の色

//3つの値から0から1の乱数
float ShatterHash(float3 p)
{
    return frac(sin(dot(p, float3(12.9898f, 78.233f, 37.719f))) * 43758.5453f);
}

#define USE_CUSTOM_VERTEX
//向きと平面の位置が同じ面は同じ乱数になるので、面ごとにばらばらに飛ぶ
void Vertex(inout VertexInput v, ModelInstance instance)
{
    float time = instance.params[0].x;
    if (time <= 0.0f)
    {
        return;
    }
    float speed = instance.params[0].y;
    float gravity = instance.params[0].z;
    float3 center = instance.params[1].xyz;

    //向きと平面の位置で面を見分ける
    float3 normal = normalize(v.normal);
    float plane = dot(v.position.xyz, normal);
    float3 key = float3(round(normal.x * 4.0f) + round(plane * 2.0f) * 0.37f, round(normal.y * 4.0f), round(normal.z * 4.0f) + round(plane * 2.0f) * 0.11f);
    float random = ShatterHash(key);
    float3 jitter = float3(ShatterHash(key + 1.3f), ShatterHash(key + 2.7f), ShatterHash(key + 4.1f)) - 0.5f;

    //面の向きとまん中から外の向きをまぜて飛ばし、重力で落とす
    float3 outward = v.position.xyz - center;
    float3 direction = normalize(normal + normalize(outward + float3(0.0f, 0.001f, 0.0f)) * 0.8f + jitter * 0.9f + float3(0.0f, 0.5f, 0.0f));
    float launch = speed * (0.35f + 0.65f * random);
    v.position.xyz += direction * launch * time;
    v.position.y -= 0.5f * gravity * time * time;
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float time = input.params[0].x;
    if (time <= 0.0f)
    {
        return;
    }
    float fadeTime = max(input.params[0].w, 0.01f);

    //はじけた瞬間はピンクに光って、最後はすうっと消える
    float glow = 1.0f - saturate(time / kPinkGlowTime);
    output.emissive += kPinkGlow * glow * 1.5f;
    output.alpha *= 1.0f - smoothstep(fadeTime * 0.55f, fadeTime, time);
#ifdef MODEL_STAGE_PS
    clip(output.alpha - 0.01f);
#endif
}
