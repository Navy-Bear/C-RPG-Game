#include <stdio.h>
#include <string.h>
#include <stdlib.h> // exit関数を使うため

// ■ 1. 勇者の設計図（構造体）
struct Hero {
    char name[20];
    int hp;
    int max_hp;
    int attack;
    int gold;
};

// ■ ステータスを表示する関数
// 変更しないのでconst を付けるのが「プロの作法」ですが、今のポインタ練習のためそのまま受け取ります
void show_status(struct Hero *h) {
    printf("\n=== %s のステータス ===\n", h->name);
    printf("HP     : %d / %d\n", h->hp, h->max_hp);
    printf("攻撃力 : %d\n", h->attack);
    printf("所持金 : %d\n", h->gold);
    printf("======================\n");
}

// ■ トレーニングする関数（ポインタで中身を書き換える）
void train(struct Hero *h) {
    if (h->hp <= 5) {
        printf(">> 体力が足りなくてトレーニングができない!\n");
        return;
    }
    printf(">> トレーニングを行った！攻撃力が上がった!\n");
    h->attack += 5; // 攻撃力アップ
    h->hp -= 5; // 体力の消費
}

// ■ 宿屋に止まる関数
void rest(struct Hero *h) {
    if (h->gold < 10) {
        printf(">> お金が足りない。。。(10G必要)\n");
        return;
    }
    printf(">> 宿屋に泊まった。HPが全回復した!\n");
    h->hp = h->max_hp;
    h->gold -= 10;
}

// ■ ★ 重要★ セーブ機能（ファイル書き込み）
void save_game(struct Hero *h) {
    FILE *fp = fopen("save.txt", "w"); // 書き込みモード
    if (fp == NULL) {
        printf("エラー： セーブができませんでした。\n");
        return;
    }

    // ファイルにデータを書き込む
    // 読み込みやすいように、スペース区切りで保存します
    fprintf(fp, "%s %d %d %d %d", h->name, h->hp, h->max_hp, h->attack, h->gold);

    fclose(fp);
    printf(">> 冒険の書(save.txt)に記録しました!\n");
}

// ■ ★ 重要★ ロード機能（読み込みファイル）
void load_game(struct Hero *h) {
    FILE *fp = fopen("save.txt", "r"); //読み込みモード
    if (fp == NULL) {
        printf(">> セーブデータが見つかりません。\n");
        return;
    }

    // ファイルからデータを読み込んで、構造体(h)にセットする
    // fscanf は scanf のファイル版です。
    fscanf(fp, "%s %d %d %d %d", h->name, &h->hp, &h->max_hp, &h->attack, &h->gold);

    fclose(fp);
    printf("冒険の書から復元しました");
}

// ■ メイン関数
int main() {
    // 初期データの作成
    struct Hero player;
    strcpy(player.name, "Usamaru");
    player.hp = 50;
    player.max_hp = 50;
    player.attack = 10;
    player.gold = 100;

    int choice;

    printf("RPGシミュレーターへようこそ!\n");

    // ■ ゲームループ（ずっと繰り返す）
    while (1) {
        show_status(&player); //常にステータスを表示

        printf("どうする？\n");
        printf("1: トレーニング 2: 宿屋(10G) 3: セーブ 4: ロード 0: 終了 > ");

        scanf("%d", &choice);

        if (choice == 0) {
            printf("ゲームを終了します\n");
            break; //ループを抜ける
        } else if (choice == 1) {
            train(&player);
        } else if (choice == 2) {
            rest(&player);
        } else if (choice == 3) {
            save_game(&player);
        } else if (choice == 4) {
            load_game(&player);
        } else {
            printf("コマンドが違います。\n");
        }
    }

    return 0;
}
