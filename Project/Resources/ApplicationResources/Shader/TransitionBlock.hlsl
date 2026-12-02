//場面切り替えの積み木と、欠片やほこりの単色
//params[0].xは積み木のドン！の縁の光
//params[0].zは1でUVが面ごとに分かれていない木目のTsumikiなので、縁ではなく面全体をふわっと光らせる
//params[0].wは1で木目を消してモデルの色だけで塗る
//params[1].xyzは縁の光の色
//params[1].wは平行投影のカメラのときだけ入る、遠近法の画面の位置を平行投影の画面の位置にする倍率で、0なら何もしない
//params[0].yは平行投影のカメラのときだけ入る、床より手前に来るように奥行きを縮める倍率

//面のUVに対する縁の光の太さと明るさ
static const float kEdgeWidth = 0.12f;
static const float kEdgeBrightness = 3.0f;
static const float kFaceBrightness = 0.8f; //Tsumikiの面全体の光の明るさ

static const float kMinDepth = 0.05f; //0で割らないためのいちばん近い奥行き
static const float kNearOffset = 0.4f; //平行投影のカメラの手前で切れる所より奥に置くために足す奥行き

#define USE_CUSTOM_VERTEX
//平行投影のカメラのときは、頂点ごとにカメラからの奥行きでわって遠近法と同じ位置にし、手前の面が大きく奥の面が小さい立体に見せる
void Vertex(inout VertexInput v, ModelInstance instance)
{
    float warp = instance.params[1].w;
    if (warp <= 0.0f)
    {
        return;
    }
    float depthScale = instance.params[0].y;

    //平行投影のカメラの右、上、正面の向きは、ビュー射影行列の列から取り出せる
    float3 right = normalize(float3(gViewProjection[0][0], gViewProjection[1][0], gViewProjection[2][0]));
    float3 up = normalize(float3(gViewProjection[0][1], gViewProjection[1][1], gViewProjection[2][1]));
    float3 forward = normalize(float3(gViewProjection[0][2], gViewProjection[1][2], gViewProjection[2][2]));

    //カメラから見た位置にして、奥行きでわった遠近法の位置を、平行投影の画面で同じ所に映る位置にする
    float3 world = mul(v.position, instance.world).xyz;
    float3 relative = world - gCameraPosition;
    float x = dot(relative, right);
    float y = dot(relative, up);
    float z = dot(relative, forward);
    float scale = warp / max(z, kMinDepth);
    float3 warped = gCameraPosition + right * (x * scale) + up * (y * scale) + forward * (z * depthScale + kNearOffset);

    //ワールドの位置をモデルの中の位置へ戻す
    float3x3 m = (float3x3)instance.world;
    float3 translate = instance.world[3].xyz;
    float3x3 cofactor = float3x3(cross(m[1], m[2]), cross(m[2], m[0]), cross(m[0], m[1]));
    float det = dot(m[0], cofactor[0]);
    float3 local = mul(cofactor, warped - translate) / det;
    v.position = float4(local, 1.0f);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    //木目を消してモデルの色だけにする
    output.color = lerp(output.color, input.instance.color.rgb, input.params[0].w);

    float glow = input.params[0].x;
    float3 glowColor = input.params[1].xyz;
    //面ごとに0から1のUVで一番近い辺までの距離で縁を出す
    float2 uv = frac(input.uv);
    float edge = min(min(uv.x, 1.0f - uv.x), min(uv.y, 1.0f - uv.y));
    float edgeMask = 1.0f - smoothstep(0.0f, kEdgeWidth, edge);
    edgeMask = lerp(edgeMask, kFaceBrightness / kEdgeBrightness, input.params[0].z);
    output.emissive += glowColor * edgeMask * glow * kEdgeBrightness;
    output.color = lerp(output.color, glowColor, glow * 0.35f);
}
