# C Counter Exercise

2026年10月6日の卒業研究Ⅰで取り組んだカウンター演習です。`main.c`はWebClassに提出したコード、`counter.c`・`counter.h`は手元の演習ファイルから公開しています。H8マイコン用の共同ソースや授業配布物は含んでいません。

## 実行方法

```sh
cc -std=c17 -Wall -Wextra -Werror main.c counter.c -o counter-demo
./counter-demo
```

## 確認済みの出力

```text
初期値は0です。
現在のカウンター値は2です。
リセット後のカウンター値は0です。
再カウント後のカウンター値は1です。
```

Macで上記コマンドによるコンパイル・実行を確認しました。

[卒業研究Ⅰの時系列へ戻る](../README.md)
