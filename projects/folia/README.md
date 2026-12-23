# Folia

**ノートから、次の行動へ。**

Folia は、ノート・タスク・プロジェクト・目標をひとつのワークスペースにまとめる、日本語対応のネイティブアプリです。学習や日常の記録だけでなく、計画を具体的なタスクに落とし込み、進捗を確認できることを目指しています。

`Personal project`　`Native apps`　`Local-first`　`In development`

> 個人開発プロジェクトの紹介ページです。アプリ本体のソースコード・配布版は公開していません。

## Preview

<p align="center">
  <img src="images/ipad-editor.png" width="57%" alt="iPad：サイドバーと週間プランの編集画面">
  <img src="images/iphone-home.png" width="32%" alt="iPhone：最近のページと今日のタスクを表示するホーム画面">
</p>

上は2026年12月21日のApple版開発画面（当時の表記は Folio）。表示内容は架空のサンプルです。

### Apple版：画面ギャラリー

<p align="center">
  <img src="images/iphone-slash.png" width="29%" alt="iPhone：スラッシュコマンドでタスクを追加">
  <img src="images/iphone-month.png" width="29%" alt="iPhone：カレンダーと選択日のタスク">
</p>

**ブロックエディタ・カレンダー**：文章を書いている途中でもタスクを挿入。期日をカレンダーで確認し、同じタスクデータへアクセスします。

<p align="center">
  <img src="images/ipad-board.png" width="47%" alt="iPad：未着手・進行中・完了のタスクボード">
  <img src="images/ipad-home-dark.png" width="47%" alt="iPad：ダークモードのホームとサイドバー">
</p>

**広い画面での作業・外観切り替え**：サイドバーでページ階層を維持しながらボードを操作。ダークモードでも同じ情報構造を保ちます。

### Android版：画面ギャラリー

<p align="center">
  <img src="images/android-task-list.png" width="29%" alt="Androidスマートフォン：タスク一覧">
  <img src="images/android-detail-dark.png" width="29%" alt="Androidスマートフォン：ダークモードの目標とページ編集">
</p>

<p align="center">
  <img src="images/android-tablet.png" width="88%" alt="Androidタブレット：ナビゲーションレール・ページ一覧・詳細のアダプティブUI">
</p>

Android版はRobolectricのネイティブ描画を使ったUIテストで取得した開発画面です。架空の旅行データを表示しており、実機撮影ではありません。狭い画面では下部ナビゲーション、広い画面ではナビゲーションレールと一覧・詳細の並列表示に切り替えます。

### Windows版：画面設計

<p align="center">
  <img src="images/windows-concept.png" width="95%" alt="Windows版の画面設計案：左にページ一覧、中央にノート、右に目標と次のタスク">
</p>

**画面設計案（実際に動作するアプリのスクリーンショットではありません）**。Windowsの広いデスクトップでは、ページの階層、本文編集、目標と次のタスクを同時に見られる構成を検討しています。ウィンドウの幅に応じて右側の情報パネルを折りたたむほか、Ctrl+Kで検索、Ctrl+Nで新規ページといったデスクトップ向け操作を想定。標準アイコン、キーボード操作、日本語IME、Narrator、ハイコントラストを検証項目に含めます。

ローカルSQLiteへの保存とJSONによる明示的なインポート／エクスポートを初期方針とし、既存のデータを上書きしない設計です。Windows実機での動作確認・配布状況は未確認のため、ここでは設計成果として紹介しています。

Linux版はGUIの実行確認が残っているため、スクリーンショットの掲載は実際の動作確認後に行います。

## UI / UX デザイン

**設計思想：OSに馴染む操作性と、データの一貫性を両立する。**

複数OSで同一の外観を強制するのではなく、操作体系は各プラットフォームに合わせ、ページ・タスク・目標の構造は共通化する方針です。

### デザインの参照基準

| プラットフォーム | 参照する公式デザインガイド | Foliaでの採用・検討内容 |
| --- | --- | --- |
| Apple | [Human Interface Guidelines](https://developer.apple.com/design/human-interface-guidelines/)・[Liquid Glassの採用](https://developer.apple.com/documentation/technologyoverviews/adopting-liquid-glass) | iPhoneのタブバーとiPad・Macのサイドバー、標準のナビゲーション・SF Symbols、対応OSのLiquid Glass素材、システム外観 |
| Android | [Material Design 3 in Compose](https://developer.android.com/develop/ui/compose/designsystems/material3)・[Adaptive apps](https://developer.android.com/develop/ui/compose/layouts/adaptive/get-started-with-adaptive-apps) | Material 3の標準コンポーネント、Material Youの配色、画面幅に応じたナビゲーションと一覧・詳細表示 |
| Windows | [Windows design guidelines / Fluent Design](https://learn.microsoft.com/en-us/windows/apps/design/)・[WinUI 3](https://learn.microsoft.com/en-us/windows/apps/winui/winui3/) | 左のナビゲーション、中央の本文、右の情報パネル、標準キーボード・アイコンとアクセシビリティ（設計案） |
| Linux | [GNOME Human Interface Guidelines](https://developer.gnome.org/hig/) | GTK 4・Libadwaita、GNOME向け標準ウィジェットとサイドバーを用いたデスクトップ設計 |

### Foliaで重視している体験

- **迷わず記録する**：ホームから最近のページ・今日のタスクへ直接移動。編集バーとブロック入力は本文の近くに配置。
- **文脈を失わない**：タスクから元のノートへ移動でき、進捗や期限の変更を元のデータに反映。
- **画面の大きさを活かす**：スマートフォンでは単一画面の移動、タブレットやデスクトップでは一覧・編集領域を並べる。
- **状態を伝える**：未着手・進行中・完了は色に加えてアイコン、ラベルや取り消し線で区別。
- **自分に合った外観**：ライト／ダークとOSの設定を活用し、内容が中心になる画面を目指す。

日本語入力・大きい文字サイズ・キーボード操作・読み上げなどのアクセシビリティについても改善を続けています。すべてのOSでの適合性を保証する段階ではありません。

## 開発した機能

| 機能 | 内容 |
| --- | --- |
| ノート・エディタ | ブロック単位の文章編集、見出し、画像、手書き、ページの階層化 |
| タスク管理 | ページ内のタスクを一覧・ボード・カレンダーに集約。期限・優先度・進捗を管理 |
| データベース | テキスト、数値、日付、選択、関連ページなどのプロパティを持つ表 |
| 目標管理 | タスクの完了件数から目標達成率と次のアクションを表示 |
| データ管理 | 自動保存、ページ履歴、コピー復元、ゴミ箱、JSONバックアップ |
| Appleプラットフォーム連携 | CloudKit同期、PencilKit、Vision、App Intents、カレンダーへの出力 |

上記はApple版を中心とした開発機能です。各OSでの対応範囲・検証状況は異なります。

## 技術スタック

| プラットフォーム | UI / 言語 | データ管理 | 状況 |
| --- | --- | --- | --- |
| Apple（iPhone・iPad・Mac・Vision Pro） | Swift / SwiftUI、必要箇所にUIKit・AppKit | SQLite、CloudKit | 開発版。Mac起動・iOS/iPadOSシミュレータ試験等を実施 |
| Android | Kotlin、Jetpack Compose、Material 3 | Room、DataStore、Coroutines | 開発版。JSON互換と端末内保存を軸に開発、実機評価は今後 |
| Windows | WinUI 3 / Windows App SDK（技術候補） | SQLite、JSON（設計方針） | 画面・データ連携設計あり。実装・実機試験の最新状態は未確認 |
| Linux | Python、GTK 4、Libadwaita | SQLite | v0.1.0 開発プレビュー。データ処理の試験済み、GUI実行確認は今後 |

OSごとの標準UIを活用しながら、データモデルと交換形式の共通化を進めています。

## 技術設計

### 1. オフラインファーストとデータの一貫性

記録やタスクは、通信がなくても端末内のデータベースに保存します。Apple版ではローカル保存とクラウド同期を分離し、保存に失敗した変更を同期済みとして扱わないようにしています。

```mermaid
flowchart LR
    UI["ネイティブUI"] --> MODEL["ページ・ブロック・タスク"]
    MODEL <--> DB[("端末内データベース")]
    DB <--> BACKUP["JSON バックアップ・交換"]
    DB <--> SYNC["同期処理（Apple版）"]
    SYNC <--> CLOUD[("CloudKit")]
```

### 2. ノートとタスクの共通データモデル

ページ本文のチェック項目とタスク一覧には同じデータを使い、別々に入力・管理する必要を減らします。期限や完了状態を更新すると、別の表示にも反映される構成です。

### 3. 同期競合と復旧

複数端末で独立して編集された場合は、時刻だけで判断して上書きせず、版の関係を比較します。競合した編集内容を保持し、利用者が確認・復元できる仕組みを開発しています。履歴とページ本体の保存にもトランザクションを利用します。

### 4. プラットフォーム間のデータ移行

Folia JSON schema 1 を共通の交換形式として、Android・Linux版のインポート／エクスポートを開発しています。Windows版でも同じ交換形式の採用を計画しています。未知の項目を可能な限り保持し、不正な階層や壊れたデータを検出した場合に既存データを破壊しないことを重視しています。全機能・全端末の完全互換を保証する段階ではありません。

## 開発成果・検証状況

2026年12月23日現在の開発記録に基づき、実施済みの確認と残る課題を分けています。

| 対象 | 確認した成果 |
| --- | --- |
| Apple 1.2（12月21日） | macOS XCTest 6件、Swift Testing 57件が成功。Mac向け署名済みビルド、iOS・visionOSシミュレータ用ビルドを確認 |
| Apple 1.1（12月21日） | iPhone・iPadシミュレータでそれぞれ67件成功。CloudKit開発環境を用いた送受信・更新・削除・競合処理の検証 |
| Linux 0.1.0（12月23日） | 11件の自動テストと、既存の交換用サンプルデータによる2件の往復試験に合格。Debian向けパッケージを作成 |

CloudKitの検証は開発環境のテスト用データで行ったもので、異なる実機間の運用や公開環境の同期を保証するものではありません。Android・Linuxを含む実機検証や外部ベータ配布を今後進めます。Windows版は設計案を掲載しており、実行・試験の確認が今後の課題です。

## 開発方針・今後の計画

- 同期・履歴・バックアップの検証と、データ損失を防ぐ設計の改善
- Apple版の少人数ベータテストと使いやすさの評価
- Android・Linux版の実機操作確認と交換形式の互換性向上
- Windows版の開発状況照合、ネイティブUI・JSON受け渡し・実機検証
- アクセシビリティ、キーボード操作、日本語入力への対応

## Project ownership

個人開発：**今村 多壱（Imamura Taichi）**  
企画、機能設計、UI/UXの方針、実装・検証・改善を継続しています。開発にはAIによる支援も活用しています。

このページでは開発成果の紹介のみを行っています。実在の利用者データ、認証情報、内部設定は掲載していません。

[GitHubプロフィールへ戻る](https://github.com/taicheese2020-design)
