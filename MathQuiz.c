#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* ------------------ Fungsi Pembantu ------------------ */

int nilai(int x){ // Menentukan nilai berdasarkan tingkat kesulitan
    switch (x) {
    case 1: return 5;
    case 2: return 10;
    case 3: return 15;
    default: return 0;
    }
}

int soal(int operasi, int maxNum) { // Membuat soal random sesuai operasi & difficulty
    int a, b, correctAnswer, userAnswer;
    // menggunakan rand() agar soal tidak membosankan dan terus terasa menyenangkan
    if (operasi == 1) {
        a = rand() % maxNum + 1;
        b = rand() % maxNum + 1;
        correctAnswer = a + b;
        printf("%d + %d = ", a, b);
    }
    else if (operasi == 2) {
        a = rand() % maxNum + 1;
        b = rand() % maxNum + 1;
        if (a < b) { int t = a; a = b; b = t; }
        correctAnswer = a - b;
        printf("%d - %d = ", a, b);
    }
    else if (operasi == 3) {
        a = rand() % maxNum + 1;
        b = rand() % maxNum + 1;
        correctAnswer = a * b;
        printf("%d * %d = ", a, b);
    }
    else if (operasi == 4) {
        int result = rand() % 10 + 1;
        b = rand() % maxNum + 1;
        a = result * b;
        correctAnswer = result;
        printf("%d / %d = ", a, b);
    }

    scanf("%d", &userAnswer);
    return (userAnswer == correctAnswer);
}

void swapInt(int *a, int *b) { //swap integer
    int t = *a;
    *a = *b;
    *b = t;
}

void swapString(char a[], char b[]) { //swap string 
    char t[100];
    strcpy(t, a);
    strcpy(a, b);
    strcpy(b, t);
}

//Melakukan sorting dengan metode bubble sort
void bubbleSort(char nama[][100], int salah[], int skor[], int n) {
    for (int i = 0; i < n - 1; i++){
        for (int j = 0; j < n - 1; j++){
            if (skor[j+1] > skor[j]) {
                swapInt(&skor[j], &skor[j+1]);
                swapInt(&salah[j], &salah[j+1]);
                swapString(nama[j], nama[j+1]);
            }
        }
    }
}

//Fungsi untuk menyimpan file score data pemain
void saveFile(char nama[], int skor) {
    FILE *fp = fopen("scores.txt", "a");
    if (fp == NULL) {
        printf("Error membuka file scores.txt!\n");
        return;
    }
    fprintf(fp, "%s %d\n", nama, skor);
    fclose(fp);
}

//Fungsi untuk membuka dan membaca file score data pemain
int loadFile(char nama[][100], int skor[]) {
    FILE *fp = fopen("scores.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int count = 0;
    while (fscanf(fp, "%s %d", nama[count], &skor[count]) == 2) {
        count++;
        if (count >= 100) break; 
    }

    fclose(fp);
    return count;
}

//Fungsi untuk menuliskan report atau data dari setiap pemain yang bermain
void printReport(char nama[], int difficulty, int salah, int skor) {
    const char *dif =
        (difficulty == 1) ? "Easy" :
        (difficulty == 2) ? "Medium" : "Hard";

    printf("\n===========================================\n");
    printf("               QUIZ REPORT                  \n");
    printf("===========================================\n");
    printf("Nama Pemain   : %s\n", nama);
    printf("Difficulty    : %s\n", dif);
    printf("Soal Benar    : %d\n", 20 - salah);
    printf("Soal Salah    : %d\n", salah);
    printf("Total Skor    : %d\n", skor);
    printf("===========================================\n\n");

    FILE *fp = fopen("report.txt", "a");
    if (fp != NULL) {
        fprintf(fp,
            "Nama: %s\nDifficulty: %s\nBenar: %d\nSalah: %d\nSkor: %d\n-----------------------------------\n",
            nama, dif, 20 - salah, salah, skor);
        fclose(fp);
    }
}

//Menampilkan Leaderboard untuk diawal permainan
void showLeaderboard() {
    char namaLB[200][100];
    int skorLB[200];
    int salahLB[200]; 

    int total = loadFile(namaLB, skorLB);
    if (total == 0) {
        printf("\nBelum ada skor tersimpan (scores.txt kosong).\n");
        return;
    }


    bubbleSort(namaLB, salahLB, skorLB, total);

    printf("\n===== LEADERBOARD =====\n");
    for (int i = 0; i < total; i++) {
        printf("%d. %s - %d\n", i+1, namaLB[i], skorLB[i]);
    }
    printf("=======================\n\n");
}


//Menampilkan seluruh Reports
void showAllReports() {
    FILE *fp = fopen("report.txt", "r");
    if (fp == NULL) {
        printf("\nBelum ada report tersimpan.\n");
        return;
    }

    char line[256];
    printf("\n===== SEMUA REPORT =====\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    printf("========================\n\n");
    fclose(fp);
}

/* ------------------ Program Utama (Menu) ------------------ */

int main() {
    srand(time(NULL)); //Menggunakan srand agar fungsi rand() dapat memberikan nilai random terus menerus saat program dijalankan

    int pilihan;
    do {
        printf("\n===== MATH QUIZ GAME =====\n");
        printf("1. Mulai Quiz\n");
        printf("2. Lihat Leaderboard\n");
        printf("3. Lihat Semua Report\n");
        printf("4. Keluar\n");
        printf("Pilih menu: ");
        if (scanf("%d", &pilihan) != 1) {
            //jika input bukan angka, bersihkan stdin dan ulang
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            pilihan = 0;
        }

        if (pilihan == 1) {
            int player;
            char nama[50][100];
            int difficulty;
            int skor[50];
            int salah[50];

            printf("Jumlah pemain: ");
            scanf("%d", &player);
            if (player <= 0) {
                printf("Jumlah pemain harus > 0\n");
                continue;
            }
            if (player > 50) {
                printf("Maksimal 50 pemain. Di-set ke 50.\n");
                player = 50;
            }

            for (int i = 0; i < player; i++){
                printf("Nama Pemain %d: ", i+1);
                scanf("%s", nama[i]);
            }

            for (int j = 0; j < player; j++){
                int score = 0;
                int benar = 0;
                int total = 0;

                printf("\nTingkat kesulitan untuk %s:\n1. Easy\n2. Medium\n3. Hard\n", nama[j]);
                printf("Pilihan: ");
                scanf("%d", &difficulty);
                if (difficulty < 1 || difficulty > 3) difficulty = 1;

                int maxNum = (difficulty == 1) ? 10 :
                             (difficulty == 2) ? 50 : 100;

                //Memberikan soal setiap segmen(Pertamabahan,Pengurangan,Perkalian,Pembagian) Total soal : 20
                printf("\n=== Pertambahan (5 soal) ===\n");
                for (int i = 0; i < 5; i++) {
                    if (soal(1, maxNum)) { score += nilai(difficulty); benar++; }
                    total++;
                }

                printf("\n=== Pengurangan (5 soal) ===\n");
                for (int i = 0; i < 5; i++) {
                    if (soal(2, maxNum)) { score += nilai(difficulty); benar++; }
                    total++;
                }

                printf("\n=== Perkalian (5 soal) ===\n");
                for (int i = 0; i < 5; i++) {
                    if (soal(3, maxNum)) { score += nilai(difficulty); benar++; }
                    total++;
                }

                printf("\n=== Pembagian (5 soal) ===\n");
                for (int i = 0; i < 5; i++) {
                    if (soal(4, maxNum)) { score += nilai(difficulty); benar++; }
                    total++;
                }

                skor[j] = score;
                salah[j] = total - benar;

                printf("\n=== TOTAL SKOR Pemain %s: %d ===\n", nama[j], score);
                saveFile(nama[j], score);
                printReport(nama[j], difficulty, salah[j], skor[j]);
            }

            //Tampilkan ranking lokal (berdasarkan hasil run ini)
            bubbleSort(nama, salah, skor, player);
            printf("\n=== RANKING ===\n");
            for (int i = 0; i < player; i++){
                printf("%d. %s - %d (Salah: %d)\n", i+1, nama[i], skor[i], salah[i]);
            }
            printf("===========================\n");

        } else if (pilihan == 2) {
            showLeaderboard();
        } else if (pilihan == 3) {
            showAllReports();
        } else if (pilihan == 4) {
            printf("\nTerima kasih telah bermain! Sampai jumpa.\n");
        } else {
            if (pilihan != 0) printf("\nPilihan tidak valid!\n");
        }

    } while (pilihan != 4);

    return 0;
}
