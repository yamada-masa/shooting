#pragma once
// BREAK THROUGH // OVERDRIVE - common design (boxes only, no assets)
// Shared by proto A/B/C. Keep light for RTX4060 (no heavy shaders).
#include <string>
#include <vector>
#include <array>

namespace overdrive {

enum class State { AUTO_FLY, CUTIN_SLOW, ACTION_PLAY, ENDING };

enum class Tag { OVERHEAT, STEALTH, DAMAGED, SYNC };

inline std::string TagName(Tag t) {
    switch (t) {
        case Tag::OVERHEAT: return "OVERHEAT";
        case Tag::STEALTH: return "STEALTH";
        case Tag::DAMAGED: return "DAMAGED";
        case Tag::SYNC: return "SYNC";
    }
    return "?";
}

struct CardDef {
    std::string id;
    std::string name_ja;
    std::string name_en;
    std::string desc;
    std::string effect;
    std::string action_text;
};

inline std::vector<CardDef> AllCards() {
    return {
        {"barrel",  "緊急バレルロール", "BARREL ROLL", "安全にすり抜け。リスクゼロ。", "タグなし/安定", "BARREL ROLL!"},
        {"graze",   "グレイズ・ダイブ", "GRAZE DIVE", "ギリギリをかすめて突破。", "CHARGE+1", "GRAZE DIVE!"},
        {"reflect", "リフレクト・シールド", "REFLECT", "レーザーを正面で弾く。", "SYNC付与", "REFLECT!"},
        {"debris",  "デブリ・ブラスト", "DEBRIS BLAST", "隕石を砕き煙幕。", "STEALTH付与", "SMOKE!"},
        {"burner",  "アフターバーナー突撃", "BURNER", "被弾覚悟のゼロ距離射撃。", "OVERHEAT+DAMAGED", "BURNER CHARGE!"},
        {"chaff",   "チャフ＆フレア", "CHAFF", "ミサイル撹乱。", "次密度DOWN", "CHAFF!"},
        {"siphon",  "エネルギー・サイフォン", "SIPHON", "敵エネ吸収。", "CHARGE+1", "SIPHON!"},
        {"phantom", "ファントム・ステップ", "PHANTOM", "STEALTH時のみ真価。死角ワープ。", "STEALTHで大DMG", "PHANTOM!"},
        {"limiter", "リミッター解除", "LIMITER OFF", "タグ効果2倍、ただし損傷。", "DAMAGED/次回2倍", "LIMITER OFF!"},
        {"pile",    "パイルバンカー", "PILE", "OVERHEAT時超威力。零距離爆発。", "OVERHEATで超火力", "PILE BUNKER!"},
        {"scan",    "タクティカル・スキャン", "SCAN", "次回手札4枚。", "次回4枚ドロー", "SCANNING..."},
        {"odcannon","オーバードライブ砲", "OVERDRIVE", "CHARGE3消費の必殺。極太ビーム。", "要CHARGE3/最終", "OVERDRIVE!!"},
    };
}

struct PhaseDef {
    std::string name;
    std::string op_text;
    float density;
};

inline std::vector<PhaseDef> AllPhases() {
    return {
        {"前衛艦隊突破", "正面に弾幕カーテン！どれでも抜けられる。演出とタグの違いを見て。", 1.0f},
        {"隕石・デブリ地帯", "デブリとレーザー複合。STEALTHで不意打ちが出る。", 1.3f},
        {"ライバル機ドッグファイト", "ライバル機。華麗に捌く？ボロボロで押す？", 1.6f},
        {"要塞防衛網", "画面が埋まる。CHARGE仕上げどき。", 2.0f},
        {"コア殲滅戦", "最後！CHARGE3で必殺。SYNCで真ルート。", 2.3f},
    };
}

struct RunState {
    std::vector<Tag> tags; // max 2, overwrite oldest
    int charge = 0;      // CHARGE stock, cap 5
    bool sync = false;
    bool odCharged = false; // true if a CHARGE3 OD was fired this run
    bool densityDown = false;
    bool scanNext = false;
    bool limiter = false;

    bool has(Tag t) const {
        for (auto v : tags) if (v == t) return true;
        return false;
    }
    void addTag(Tag t) {
        for (auto v : tags) if (v == t) return; // already
        tags.push_back(t);
        while (tags.size() > 2) tags.erase(tags.begin());
    }
};

inline std::string EndingFor(const RunState& s) {
    bool hasS = s.has(Tag::STEALTH);
    bool hasD = s.has(Tag::DAMAGED) || s.has(Tag::OVERHEAT);
    // A route: SYNC plus stored charge, or a charged OD firing (spending resets charge).
    if (s.sync && (s.charge >= 1 || s.odCharged)) return "A";
    if (hasD) return "B";
    if (hasS) return "C";
    return "A-";
}

} // namespace overdrive
