# libcocoa

libcocoa は、AppKit など、主に Objective-C や Swift での利用を前提に提供されている macOS の公開 API を、C のアプリケーションから使えるようにするライブラリです。

## 実装方針

- **C で実装できる機能は C でバインドします。** Objective-C の公開メソッドは、原則として `objc_msgSend` などのランタイム API で呼び出し、バインディングを C のソースだけで実装します。
- **C から呼び出せる公開の経路がない場合に限り、Objective-C または Swift と連携します。** 新しい macOS の機能にも同じ判断を適用します。必要な処理だけをブリッジに置き、利用側には C API を提供します。
- **macOS がすでに C で公開している API は、ラップの優先度を下げます。** Core Foundation や Core Graphics の C API はそのまま利用できます。libcocoa と組み合わせたときに、型変換や繰り返しの処理が簡単になる場合は、利便性のための C ラッパーを追加できます。

## 現在の対応範囲と計画

現在は初期開発段階で、AppKit のアプリケーション、ウィンドウ、ビュー、ボタン、アラート、メニューの基本操作の一部を提供しています。既存の公開 API は変更される可能性があります。

今後は、対象となる macOS API を棚卸しし、C アプリケーションでの用途と C からの呼び出し可否を確認したうえで、優先度の高いものから実装します。候補と実装順は [API の棚卸しとロードマップ](docs/api-roadmap.md) を参照してください。

候補の補充、調査、実装、検証を繰り返す手順と初回の作業範囲は、[C バインディングの継続開発計画](docs/binding-development-plan.md) にまとめています。

## システム要件

- macOS と macOS SDK
- CMake 3.16 以降
- C99 対応コンパイラ

## ビルド方法

```bash
cmake -S . -B build
cmake --build build
```

Apple Silicon と Intel の両方を含むユニバーサルバイナリを作るには、構成時に `-DCMAKE_OSX_ARCHITECTURES='arm64;x86_64'` を指定します。

## 使用方法

```c
#include <libcocoa/libcocoa.h>

int main(void) {
    id pool = NSAutoreleasePool_new();
    
    id app = NSApplication_sharedApplication();
    NSApplication_setActivationPolicy(app, NSApplicationActivationPolicyRegular);
    
    id mainMenu = NSMenu_createApplicationMenu("My App");
    NSApplication_setMainMenu(app, mainMenu);
    ObjC_release(mainMenu);
    NSApplication_finishLaunching(app);
    
    CGRect rect = CGRectMake(300, 300, 400, 200);
    id window = NSWindow_alloc();
    window = NSWindow_initWithContentRect(window, rect, 
        NSWindowStyleMaskTitled | NSWindowStyleMaskClosable, 
        NSBackingStoreBuffered, NO);
    
    NSWindow_setTitle(window, NSString_stringWithUTF8String("Hello libcocoa"));
    NSWindow_makeKeyAndOrderFront(window, nil);
    NSApplication_activateIgnoringOtherApps(app, YES);
    
    NSApplication_run(app);
    
    NSAutoreleasePool_drain(pool);
    return 0;
}
```

AppKit の操作はメインスレッドで行います。`alloc` と `init` で生成したオブジェクトは呼び出し側が所有します。たとえばアプリケーションにメニューを設定した後は、上の例のように `ObjC_release` で呼び出し側の所有分を解放できます。`NSWindow` は既定で閉じたときに AppKit が解放します。ボタンのターゲットは、ボタンがアクションを送る間は呼び出し側で保持します。

`NSAlert_runModal` は選択されたボタンに対応する `NSModalResponse` を返します。最初に追加したボタンの応答は `NSAlertFirstButtonReturn` です。`NSAlert_release` でアラートを解放できます。

起動完了の通知は `NSApplication_setDidFinishLaunchingCallback` で `NSApplication_finishLaunching` や `NSApplication_run` より前に登録します。ウィンドウが閉じる直前の通知は `NSWindow_setWillCloseCallback` で登録できます。コールバックと一緒に渡すコンテキストは登録中有効に保ち、解除する場合はコールバック引数に `NULL` を渡します。別のデリゲートが設定されているアプリやウィンドウへの登録は `NO` を返します。

### 別の CMake プロジェクトから利用する

```bash
cmake --install build --prefix "$PWD/install"
```

利用側の CMake 構成時に `CMAKE_PREFIX_PATH` へインストール先を指定し、対象の実行ファイルを `libcocoa::libcocoa` にリンクします。

```cmake
find_package(libcocoa CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE libcocoa::libcocoa)
```

## プロジェクト構造

```text
libcocoa/
├── include/libcocoa/     # パブリックヘッダー
│   ├── common/          # 共通型とユーティリティ
│   └── appkit/          # AppKitラッパー
├── src/                 # 実装ファイル
├── examples/            # サンプルアプリケーション
├── docs/                # API の棚卸しと継続開発計画
├── standalone/          # 単独でビルドできるウィンドウの例
├── reference/           # Objective-C ランタイムの参考実装
└── tests/               # 基本動作のテスト
```

## サンプル

リポジトリのルートからサンプルを実行できます。

```bash
./build/examples/minimal_window
./build/examples/simple_window
./build/examples/button_example
./build/examples/text_input
./build/examples/open_file
./build/examples/choose_save_path
```

`minimal_window` は、アプリの起動完了時とウィンドウのクローズ時に端末へメッセージを出力します。ウィンドウを閉じた後は、アプリケーションメニューの Quit で終了できます。

`text_input` は編集欄の値を Print ボタンで端末に出力します。ラベルと編集欄の生成には macOS 10.12 以降が必要です。`NSControl_stringValue` が返す文字列と `NSString_UTF8String` が返す UTF-8 バイト列は借用値です。呼び出した範囲を超えてバイト列を保持する場合はコピーします。

`open_file` はファイルを一つ選び、選択したパスを端末へ出力します。最初の引数で開始フォルダを指定できます。`NSSavePanel_runModal` が `NSModalResponseOK` を返した場合に、`NSSavePanel_URL` から借用 URL を取得します。macOS 10.9 以降では `NSURL_getFileSystemRepresentation` でパスを呼び出し側のバッファへコピーできます。

`choose_save_path` は保存先を選び、確定したパスを端末へ出力します。第1引数に開始フォルダ、第2引数に初期ファイル名を指定できます。パネルが `NSModalResponseOK` を返すと、`NSSavePanel_URL` から保存先の借用 URL を取得できます。ファイルの書き込みは、その URL を受け取った利用側が行います。

## テスト

テストを有効にしてビルドすると、メニュー、ウィンドウ、ボタンの生成、ボタンのアクション、アラートの戻り値をウィンドウを表示せずに確認できます。アプリとウィンドウのライフサイクルについては、コールバックへの通知、登録の入れ替えと解除、既存デリゲートの保持を確認します。

ファイルパネルの生成テストは、macOS のファイルダイアログ用サービスへ接続できるデスクトップセッションで実行します。

```bash
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
cd build
ctest --output-on-failure
```

## ライセンス

詳細は [LICENSE](LICENSE) ファイルを参照してください。
