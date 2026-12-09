//見た目には何も描かず、影だけを落とす板にするシェーダー
//体の頂点を光の進む向きにそって床の高さまで動かし、床にぺたんとつぶれた体にして影を落とす
//床の上でつぶれているので、体そのものには影が落ちず、足元には体と同じ形の影ができる
//params[0].xyzは光の進む向きで、下向きのyがマイナス
//params[0].wは体をつぶす床の高さ
//params[1].xはつぶしたあとに残す厚みの割合で、ぺらぺらの面にすると影の計算がずれてしま模様に欠けるので少しだけ厚みを残す

#define USE_CUSTOM_VERTEX
//ワールドの位置で光の向きにそって床までずらし、モデルの中の位置へ戻す
void Vertex(inout VertexInput v, ModelInstance instance)
{
    float3 lightTravel = instance.params[0].xyz;
    float floorHeight = instance.params[0].w;
    float keep = saturate(instance.params[1].x);
    if (lightTravel.y > -0.01f)
    {
        return;
    }
    float3 worldPosition = mul(v.position, instance.world).xyz;
    float along = (worldPosition.y - floorHeight) / lightTravel.y;
    float3 pressed = worldPosition - lightTravel * along * (1.0f - keep);

    //ワールドの行列の逆を使って、モデルの中の位置へ戻す
    float3 rowX = instance.world[0].xyz;
    float3 rowY = instance.world[1].xyz;
    float3 rowZ = instance.world[2].xyz;
    float3 offset = instance.world[3].xyz;
    float determinant = dot(rowX, cross(rowY, rowZ));
    if (abs(determinant) < 0.000001f)
    {
        return;
    }
    float3x3 undo = transpose(float3x3(cross(rowY, rowZ), cross(rowZ, rowX), cross(rowX, rowY))) / determinant;
    v.position.xyz = mul(pressed - offset, undo);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
#ifdef MODEL_STAGE_PS
    clip(-1.0f);
#endif
    output.alpha = 0.0f;
}
