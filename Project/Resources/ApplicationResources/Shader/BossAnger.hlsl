//怒ったボスの体で、黒い目や線のほかを怒りの強さだけ赤くして、強い怒りではどくどく赤く光らせる
//params[0].xは怒りの強さで、0で元のまま、1でいちばん赤い
//params[0].yは段階が上がった瞬間のプンプンで、1から0へ減る
//params[0].zは形態が変わるときに白く光る強さで、0から1
//params[0].wは形態ごとに体のふちが光る強さで、params[1].xyzがその色
//params[1].wはつやつやのコーティングで、つや×10000、ひび×100、ピカッを0から99で足した値。0ならコーティングなし

static const float3 kAngerRed = float3(0.95f, 0.12f, 0.08f); //怒った赤
static const float kInkLimit = 0.06f; //この明るさより暗い所は目や線の黒としてそのまま
static const float kMaxTint = 0.8f; //いちばん怒ったときに赤へ寄せる割合
static const float kGrainKeep = 1.3f; //木目の明るさの差を赤の中に残す強さ
static const float kPulseSpeed = 6.0f; //どくどく光る速さ
static const float kPulseGlow = 0.22f; //いちばん怒ったときのどくどくの明るさ
static const float kPuffGlow = 0.5f; //プンプンの瞬間の明るさ
static const float3 kFlashWhite = float3(1.0f, 0.97f, 1.0f); //形態が変わるときに光る白
static const float kFlashGlow = 0.6f; //白く光るときに足す明るさ
static const float kRimPower = 2.5f; //大きいほどふちの細い所だけ光る
static const float kRimPulseSpeed = 2.5f; //ふちの光がゆっくり明るくなったり暗くなったりする速さ

static const float3 kCoatLight = float3(-0.349f, 0.848f, -0.399f); //つやの光りを出す光の向き
static const float3 kCoatWhite = float3(1.0f, 0.99f, 0.97f); //つやの光りの色
static const float kCoatShininess = 90.0f; //白く鋭い光りの鋭さ
static const float kCoatSpecGlow = 0.25f; //白く鋭い光りの明るさ。ボスの面は平らで面ごと光るので弱め
static const float kCoatSheenPower = 10.0f; //ふんわり広い光りの鋭さ
static const float kCoatSheenGlow = 0.06f; //ふんわり広い光りの明るさ
static const float kCoatGlossMax = 0.45f; //ピカッの間でなければ、つやの光りをこれより明るくしない
static const float kCoatFresnelPower = 3.0f; //大きいほどふちの細い所だけ光る
static const float kCoatFresnelGlow = 0.3f; //ふちのうっすら白い光りの明るさ
static const float3 kSweepDirection = float3(0.45f, 0.8f, 0.4f); //光の帯が走る向き
static const float kSweepScale = 0.12f; //光の帯の間かくで、小さいほど帯がまばら
static const float kSweepSpeed = 0.35f; //光の帯が走る速さ
static const float kSweepWidth = 0.035f; //光の帯の太さ
static const float kSweepGlow = 0.45f; //ふだんの光の帯の明るさ
static const float kShineSweepGlow = 1.6f; //ピカッの間に光の帯へ足す明るさ
static const float kShineGlow = 0.55f; //ピカッの間に全身へ足す明るさ
static const float kShineRimGlow = 0.8f; //ピカッの間にふちへ足す明るさ
static const float kShineSweepSpeed = 3.0f; //ピカッの間に光の帯が走る速さ
static const float kCrackScale = 1.6f; //ひびの網目の細かさ
static const float kCrackWidth = 0.05f; //ひびの線の太さ
static const float3 kCrackDark = float3(0.18f, 0.12f, 0.16f); //ひびの線の暗い色
static const float kCrackGlint = 0.6f; //ひびのふちの白い光りの明るさ

//0から1の乱数
float CoatHash(float3 p)
{
    return frac(sin(dot(p, float3(127.1f, 311.7f, 74.7f))) * 43758.5453f);
}

//ひびの網目。いちばん近い点と2番目に近い点の差が小さい所が線で、xに差、yにいちばん近い点の乱数を返す
float2 CrackCells(float3 p)
{
    float3 cell = floor(p);
    float nearest = 10.0f;
    float second = 10.0f;
    float pick = 0.0f;
    [unroll]
    for (int z = -1; z <= 1; ++z)
    {
        [unroll]
        for (int y = -1; y <= 1; ++y)
        {
            [unroll]
            for (int x = -1; x <= 1; ++x)
            {
                float3 other = cell + float3(x, y, z);
                float3 seed = other + float3(CoatHash(other), CoatHash(other + 1.7f), CoatHash(other + 3.1f));
                float gap = length(p - seed);
                if (gap < nearest)
                {
                    second = nearest;
                    nearest = gap;
                    pick = CoatHash(other + 9.2f);
                }
                else if (gap < second)
                {
                    second = gap;
                }
            }
        }
    }
    return float2(second - nearest, pick);
}

void Surface(SurfaceInput input, inout SurfaceOutput output)
{
    float anger = saturate(input.params[0].x);
    float puff = saturate(input.params[0].y);

    //黒い所は赤くしない
    float3 base = output.color;
    float bright = dot(base, float3(0.299f, 0.587f, 0.114f));
    float isSkin = smoothstep(kInkLimit, kInkLimit * 2.0f, bright);

    //木目の明るさを残したまま赤へ寄せる
    float3 red = kAngerRed * saturate(0.35f + bright * kGrainKeep);
    output.color = lerp(base, red, anger * kMaxTint * isSkin);

    //強く怒るほどどくどく光り、プンプンの瞬間はぱっと光る
    float pulse = 0.5f + 0.5f * sin(input.time * kPulseSpeed);
    output.emissive += kAngerRed * isSkin * (anger * anger * kPulseGlow * pulse + puff * kPuffGlow);

    //形態ごとに、カメラから見た体のふちをその形態の色でふんわり光らせる
    float rimStrength = input.params[0].w;
    if (rimStrength > 0.001f)
    {
        float3 toCamera = normalize(gCameraPosition - input.worldPosition);
        float facing = saturate(dot(normalize(input.normal), toCamera));
        float rim = pow(1.0f - facing, kRimPower);
        float rimPulse = 0.8f + 0.2f * sin(input.time * kRimPulseSpeed);
        output.emissive += input.params[1].xyz * rim * rimStrength * rimPulse;
    }

    //つやつやのコーティング。色は変えずに、白く鋭い光りとふちの光りと走る光の帯を足して、見るからに硬そうにする
    float packed = input.params[1].w;
    float coat = floor(packed / 10000.0f) / 99.0f;
    float crack = floor(fmod(packed, 10000.0f) / 100.0f) / 99.0f;
    float shine = fmod(packed, 100.0f) / 99.0f;
    if (coat > 0.001f)
    {
        float3 coatNormal = normalize(input.normal);
        float3 toViewer = normalize(gCameraPosition - input.worldPosition);
        float viewFacing = saturate(dot(coatNormal, toViewer));
        float3 halfway = normalize(kCoatLight + toViewer);
        float spec = saturate(dot(coatNormal, halfway));
        float sharp = pow(spec, kCoatShininess);
        float sheen = pow(spec, kCoatSheenPower);
        float fresnel = pow(1.0f - viewFacing, kCoatFresnelPower);

        //斜めに走る光の帯。ピカッの間は速く明るく走る
        float sweepTime = input.time * (kSweepSpeed + shine * kShineSweepSpeed);
        float sweepPhase = dot(input.worldPosition, normalize(kSweepDirection)) * kSweepScale - sweepTime;
        float band = 1.0f - smoothstep(0.0f, kSweepWidth, abs(frac(sweepPhase) - 0.5f));
        float bandGlow = band * (kSweepGlow + shine * kShineSweepGlow);

        //平らな面は面ごと同じ明るさになるので、面全体がまっ白にならないように上を抑える
        float gloss = min(sharp * kCoatSpecGlow + sheen * kCoatSheenGlow + fresnel * kCoatFresnelGlow + bandGlow, kCoatGlossMax);
        gloss += shine * (kShineGlow + fresnel * kShineRimGlow);
        output.emissive += kCoatWhite * gloss * coat;

        //剥がれる前は、網目のひびがだんだん増えて全身に走る
        if (crack > 0.001f)
        {
            float2 cells = CrackCells(input.worldPosition * kCrackScale);
            float isCracked = step(cells.y, crack * 1.05f);
            float crackLine = (1.0f - smoothstep(kCrackWidth * 0.5f, kCrackWidth, cells.x)) * isCracked;
            float crackEdge = (1.0f - smoothstep(kCrackWidth, kCrackWidth * 2.5f, cells.x)) * isCracked;
            output.color = lerp(output.color, kCrackDark, crackLine * 0.85f);
            output.emissive += kCoatWhite * (crackEdge - crackLine) * kCrackGlint * coat;
        }
    }

    //形態が変わるときは体じゅうを白く光らせる
    float flash = saturate(input.params[0].z);
    output.color = lerp(output.color, kFlashWhite, flash * 0.85f);
    output.emissive += kFlashWhite * flash * kFlashGlow;
}
