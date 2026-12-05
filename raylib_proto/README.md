# BREAK THROUGH // OVERDRIVE — RayLib C++ protos (boxes only)

design.md の箱だけ試作。アセットなし、RTX4060配慮 (Box/Sphere/Cylinderのみ)。

## 構成
- `src/common.hpp` — 12カード / 5フェーズ / タグ / エンディング判定の共通仕様
- `src/main.cpp` — Proto A: コアループ (AUTO_FLY → CUTIN_SLOW → ACTION_PLAY → ENDING) `overdrive`
- `src/cine.cpp` — Proto B: シネマティック絵作り検証 `cine_proto`
- `src/card.cpp` — Proto C: カードシナジー即時シム `card_proto`

## ビルド (Windows + MinGW + Ninja)
```cmd
cd raylib_proto
cmake -S . -B build2 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build2 --target overdrive card_proto cine_proto
.\build2\overdrive.exe
.\build2\cine_proto.exe
.\build2\card_proto.exe
```

初回は raylib 5.5 を git fetch するので数分かかる。
社内TLSで転けたら `set CMAKE_TLS_VERIFY=0` ではなく git 方式にしているのでそのままでOK。

## 操作
- Proto A: 1/2/3(+4)でカード選択、Rでリスタート
- Proto B: 1-9で各カードの3Dアクション、Spaceでスロー、Rでリセット
- Proto C: 1-4で選択、Aで100回自動シム、Rでリセット

## 面白さ検証
`docs/fun_review.md` の5軸で見る。箱でも伝わるかを最優先。
