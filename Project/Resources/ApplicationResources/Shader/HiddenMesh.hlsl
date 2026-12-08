//モデルの中で見せたくないメッシュに付けて、何も描かないようにする
//お城の中のもとの旗を隠して、かわりに作った旗だけを見せるのに使う

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
#ifdef MODEL_STAGE_PS
    clip(-1.0f);
#endif
    output.alpha = 0.0f;
}
