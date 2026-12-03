//床にはめるお城を描く
//下の層のお城は今の層の床にかからないように上を切り、カメラに近い手前と右の壁の近くにキャラがいるときはその壁を透かす
//params[0].xはこの高さより上を描かない高さ
//params[0].yはこのZより手前を手前の壁として透かすZ
//params[1].yはこのXより右を、カメラに近い右の壁として透かすX
//params[0].zは手前の壁の濃さ
//params[0].wは色に掛ける明るさで、下の層は暗くする
//params[1].xは全体の濃さで、ボスが落ちる間の上の層は床と同じだけ透ける

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float clipTop = input.params[0].x;
    float nearZ = input.params[0].y;
    float nearAlpha = input.params[0].z;
    float brightness = input.params[0].w;
    float fade = input.params[1].x;
#ifdef MODEL_STAGE_PS
    clip(clipTop - input.worldPosition.y);
#endif
    float nearX = input.params[1].y;
    float isNear = max(step(input.worldPosition.z, nearZ), step(nearX, input.worldPosition.x));
    output.color *= brightness;
    output.alpha *= fade * lerp(1.0f, nearAlpha, isNear);
}
