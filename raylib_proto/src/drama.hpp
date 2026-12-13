#pragma once
#include <string>
#include <utility>
#include <vector>
#include <cstring>

// ---- DRAMA-1 loader core (裁定不変) ----
// 推奨既定で実装（Claude裁定後にloader-design §5差し替え点で追随）: R2=勝利時のみJSON化・敗北時は現行フォールバック維持 /
// R3=背景JSON優先 / R1=シーン単位送り（1シーン=1ページ）/ R5=STORY描画はSlice2として除外 / R4=midbattle保持のみ / R6=実在マップのみ解決（昇格なし）/ R7=chars通り表示 / R8=speaker:「text」書式。
// フォールバック契約: JSON欠落・破損・検証落ち時は当該ステージ/シーンを落とし、描画側は現行ハードコードへ戻る。クラッシュ禁止（例外なし・失敗時はfalse）。
struct DramaChar { std::string id, expr, pos; };
struct DramaLine { std::string type, speaker, text; float wait = 0; };
struct DramaScene {
    std::string id, phase, bg, bgm;
    int index = 0, total = 0;
    float fxFlash = 0, fxShake = 0; // 保持のみ。表示適用はR4差し替え点
    std::vector<DramaChar> chars;
    std::vector<DramaLine> lines;
    bool dropped = false; // 検証落ち時のマーカ（シーン単位で落とす）
};
struct DramaStage {
    std::string id, title, boss;
    std::vector<DramaScene> scenes;
    bool ok = false; // 1シーンでも有効なものがあればtrue。全滅・必須欠落・ロード失敗時はfalse
};
struct JsonVal {
    enum Kind { Null, Bool, Num, Str, Arr, Obj } kind = Null;
    bool b = false;
    double num = 0;
    std::string s; // Str: UTF-8バイト列そのまま（\uXXXXのみUTF-8へ変換）
    std::vector<JsonVal> arr;
    std::vector<std::pair<std::string, JsonVal>> obj;
    const JsonVal *find(const char *key) const {
        if (kind != Obj) return nullptr;
        for (auto &kv : obj) if (strcmp(kv.first.c_str(), key) == 0) return &kv.second;
        return nullptr;
    }
};
struct DramaAssets {
    std::vector<std::string> bgIds, bgmIds;
    std::vector<std::pair<std::string, std::vector<std::string>>> charExprs;
};

extern DramaAssets gDramaAssets;
extern DramaStage gDramaStages[3];
extern bool gDramaOk[3];

bool LoadDramaAssets(DramaAssets &out);
bool LoadDramaStage(int no, DramaStage &out);
const DramaScene *DramaFindScene(const DramaStage &st, const char *phase, int index1based);
int DramaCountPhase(const DramaStage &st, const char *phase);
