# pipex

入力ファイルから2つ以上のコマンドを通し、最後の出力をファイルに送る 42 の C 課題です。短い入力と、パイプの容量に収まらない入力を同じ仕組みで処理します。

## 1本のパイプを作る

```sh
make
printf 'apple\npear\napple\n' > fruit.txt
./pipex fruit.txt "grep apple" "wc -l" count.txt
cat count.txt
```

結果は `2` です。シェルでの `< fruit.txt grep apple | wc -l > count.txt` に相当します。入力を読む子プロセスと出力を書く子プロセスを起動し、親は不要な端を閉じて両方の終了を待ちます。

## 複数段と追記

```sh
make bonus
./pipex_bonus fruit.txt cat sort uniq kinds.txt
./pipex_bonus here_doc END cat "wc -l" totals.txt <<'INPUT'
one
two
END
INPUT
```

最初の例ではファイルに `apple`、`pear` が1行ずつ残ります。2つ目は `END` だけの行で入力を終え、行数を出力ファイルの末尾に追記します。通常モードは上書きです。

## コマンドと終了値

1段を引数1つで渡します。内部の区切りは空白とタブで、引数内の引用符の解釈、変数展開、ワイルドカード、シェル組み込みは扱いません。スラッシュを含むコマンドは指定のパスを使い、それ以外は PATH の空でない各ディレクトリを順に試します。

- 最後のコマンドの終了値がパイプラインの終了値になります。
- 見つかったが実行できない場合は `126`、見つからない場合は `127` です。
- 入力ファイルを開けない場合でも、後続のコマンドは空の入力で動きます。

## 検査

```sh
make test
make asan_test
```

Bash、Python 3、GNU の `timeout` が必要です。[検査スクリプト](tests/run_tests.sh)は一時フォルダ内で入出力、終了値、コマンド探索、複数段、1 MBを超えるヒアドキュメントを確認します。AddressSanitizer の実行ではリーク検出を無効にしています。通常のビルドに戻すには `make re && make bonus` を実行します。
