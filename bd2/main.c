#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

// 1. Struct тодорхойлолт (Сагсан бөмбөгийн тоглогч)
typedef struct {
    char name[50];
    char team[50];
    int games;
    int points;
} Player;

// 2. Хэрэглэгчийн функцүүдийн прототипүүд
void loadFromFile(Player p[], int *count);
void saveToFile(Player p[], int count);
void addPlayer(Player p[], int *count);
void displayPlayers(Player p[], int count);
void searchPlayer(Player p[], int count);
void sortPlayers(Player p[], int count);
int calculateTotalPoints(Player p[], int count);
void showMenu();

// main функц 40 мөрөөс бага байх шаардлагыг хангасан
int main() {
    Player players[MAX];
    int count = 0, choice;

    loadFromFile(players, &count); // Файлаас өгөгдөл унших

    do {
        showMenu();
        // Буруу оролтоос хамгаалах (Үсэг/тэмдэгт оруулахад унахгүй)
        if (scanf("%d", &choice) != 1) {
            printf("Алдаа: Зөвхөн тоон утга оруулна уу!\n");
            while (getchar() != '\n'); 
            continue;
        }

        switch (choice) {
            case 1: addPlayer(players, &count); break;
            case 2: displayPlayers(players, count); break;
            case 3: searchPlayer(players, count); break;
            case 4: sortPlayers(players, count); break;
            case 5: printf("Лигийн нийт оноо (Рекурс): %d\n", calculateTotalPoints(players, count)); break;
            case 0: saveToFile(players, count); printf("Өгөгдөл хадгалагдлаа. Баяртай!\n"); break;
            default: printf("Буруу сонголт! Дахин оролдоно уу.\n");
        }
    } while (choice != 0);

    return 0;
}

void showMenu() {
    printf("\n=== САГСАН БӨМБӨГИЙН ЛИГИЙН СТАТИСТИК ===\n");
    printf("1. Тоглогч нэмэх\n");
    printf("2. Тоглогчдын жагсаалт харах\n");
    printf("3. Тоглогч хайх (Нэрээр)\n");
    printf("4. Оноогоор эрэмбэлэх\n");
    printf("5. Нийт оноо бодох (Рекурс)\n");
    printf("0. Хадгалаад гарах\n");
    printf("Сонголт: ");
}

// Файлаас унших (fopen, fscanf)
void loadFromFile(Player p[], int *count) {
    FILE *file = fopen("players_data.txt", "r");
    if (file == NULL) return;
    *count = 0;
    while (fscanf(file, "%49s %49s %d %d", p[*count].name, p[*count].team, &p[*count].games, &p[*count].points) == 4) {
        (*count)++;
    }
    fclose(file);
}

// Файлд хадгалах (fopen, fprintf)
void saveToFile(Player p[], int count) {
    FILE *file = fopen("players_data.txt", "w");
    if (file == NULL) {
        printf("Файл хадгалахад алдаа гарлаа!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %s %d %d\n", p[i].name, p[i].team, p[i].games, p[i].points);
    }
    fclose(file);
}

// Заагч (pointer) ашиглаж өгөгдөл нэмэх
void addPlayer(Player p[], int *count) {
    if (*count >= MAX) {
        printf("Санах ой дүүрсэн байна!\n");
        return;
    }
    char tempName[50], tempTeam[50];
    printf("Тоглогчийн нэр (зайгүй бичнэ үү): ");
    scanf("%49s", tempName);
    strcpy(p[*count].name, tempName); // string.h - strcpy

    printf("Багийн нэр (зайгүй бичнэ үү): ");
    scanf("%49s", tempTeam);
    strcpy(p[*count].team, tempTeam);

    printf("Тоглосон тоглолтын тоо: ");
    while (scanf("%d", &p[*count].games) != 1 || p[*count].games < 0) {
        printf("Буруу утга! Эерэг тоо оруулна уу: ");
        while (getchar() != '\n');
    }

    printf("Авсан нийт оноо: ");
    while (scanf("%d", &p[*count].points) != 1 || p[*count].points < 0) {
        printf("Буруу утга! Эерэг тоо оруулна уу: ");
        while (getchar() != '\n');
    }

    (*count)++;
    printf("Тоглогч амжилттай бүртгэгдлээ!\n");
}

void displayPlayers(Player p[], int count) {
    if (count == 0) {
        printf("Бүртгэлтэй тоглогч байхгүй байна.\n");
        return;
    }
    printf("\n--- ТОГЛОГЧДЫН ЖАГСААЛТ ---\n");
    for (int i = 0; i < count; i++) {
        double avg = (p[i].games > 0) ? (double)p[i].points / p[i].games : 0.0;
        printf("%d. %s (Баг: %s) - Тоглолт: %d | Оноо: %d | Дундаж: %.1f\n",
               i + 1, p[i].name, p[i].team, p[i].games, p[i].points, avg);
    }
}

// Нэрээр хайх (string.h - strcmp)
void searchPlayer(Player p[], int count) {
    char target[50];
    printf("Хайх тоглогчийн нэр: ");
    scanf("%49s", target);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(p[i].name, target) == 0) {
            printf("Олдлоо -> Нэр: %s | Баг: %s | Тоглолт: %d | Оноо: %d\n",
                   p[i].name, p[i].team, p[i].games, p[i].points);
            found = 1;
        }
    }
    if (!found) {
        printf("'%s' нэртэй тоглогч олдсонгүй.\n", target);
    }
}

// Оноогоор буурахаар эрэмбэлэх
void sortPlayers(Player p[], int count) {
    if (count == 0) {
        printf("Эрэмбэлэх өгөгдөл алга.\n");
        return;
    }
    Player temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (p[i].points < p[j].points) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
    printf("Тоглогчдыг оноогоор эрэмбэллээ:\n");
    displayPlayers(p, count);
}

// Рекурсив функц (Нийт оноог тооцоолох)
int calculateTotalPoints(Player p[], int count) {
    if (count <= 0) return 0;
    return p[count - 1].points + calculateTotalPoints(p, count - 1);
}