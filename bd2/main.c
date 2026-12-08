#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARDS  100
#define NAME_LEN   48
#define FARE       1000   
#define RIDES_PER  4      
#define WARN_LIMIT 2000   
#define DATA_FILE  "data/cards.txt"

/* Нэг картын мэдээлэл */
typedef struct {
    int  id;
    char owner[NAME_LEN];
    int  balance;   /* сөрөг болж болно (дүрэм 4) */
    int  spent;     /* нийт зарцуулсан */
} Card;

/* Бүхэл тоо уншина,Буруу бол дахин асууна. */
int readInt(const char *prompt, int min, int max)
{
    char buf[64], *end;
    long v;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
        return min;                    /* оролт дууссан */
        }
        v = strtol(buf, &end, 10);
        if (end == buf || (*end != '\n' && *end != '\0')) {
        printf("  Алдаа: бүхэл тоо оруулна уу.\n");
        } else if (v < min || v > max) {
        printf("  Алдаа: %d-аас %d хооронд оруулна уу.\n", min, max);
        } else {
        return (int)v;
        }
    }
}

/* Нэр уншина, Хоосон, '|' агуулсан бол дахин асууна. */
void readName(const char *prompt, char *out)
{
    char buf[128];
    size_t len;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
        strcpy(out, "Нэргүй");
        return;
        }
        buf[strcspn(buf, "\r\n")] = '\0';
        len = strlen(buf);
        if (len == 0) {
        printf("  Алдаа: нэр хоосон байна.\n");
        } else if (len >= NAME_LEN) {
        printf("  Алдаа: нэр хэт урт (дээд тал нь %d байт).\n", NAME_LEN - 1);
        } else if (strchr(buf, '|') != NULL) {
        printf("  Алдаа: '|' тэмдэгт хориотой.\n");
        } else {
        strcpy(out, buf);
        return;
        }
    }
}

/* Үлдэгдлээс төлөв гаргана */
const char *statusText(int balance)
{
    if (balance < 0) {
    return "Дутсан";
    } else if (balance < WARN_LIMIT) {
    return "Бага";
    }
    return "Хангалттай";
}

/* Рекурсив: эхний n картын нийт үлдэгдэл */
int totalBalance(const Card *cards, int n)
{
    if (n == 0) {
    return 0;
    }
    return cards[n - 1].balance + totalBalance(cards, n - 1);
}

/* ID-аар шугаман хайлт: индекс эсвэл -1 */
int findById(const Card *cards, int n, int id)
{
    int i;
    for (i = 0; i < n; i++) {
    if (cards[i].id == id) {
    return i;
    }
    }
    return -1;
}

/* Нэрээр хайлт (strcmp): индекс эсвэл -1 */
int findByName(const Card *cards, int n, const char *name)
{
    int i;
    for (i = 0; i < n; i++) {
    if (strcmp(cards[i].owner, name) == 0) {
    return i;
    }
    }
    return -1;
}

/* UTF-8 тэмдэгтийн тоо (кирилл нэрийг хүснэгтэд зэрэгцүүлэхэд) */
int charCount(const char *s)
{
    size_t i, len = strlen(s);
    int count = 0;
    for (i = 0; i < len; i++) {
    if (((unsigned char)s[i] & 0xC0) != 0x80) {
    count++;
    }
    }
    return count;
}

void printMenu(void)
{
    printf("\n=== АВТОБУСНЫ КАРТЫН СИСТЕМ ===\n");
    printf("1. Карт нэмэх\n");
    printf("2. Бүх картыг харуулах\n");
    printf("3. Карт хайх (ID-аар)\n");
    printf("4. Карт хайх (нэрээр)\n");
    printf("5. Өдрийн суудал бүртгэх\n");
    printf("6. Карт цэнэглэх\n");
    printf("7. Үлдэгдлээр эрэмбэлэх (бага -> их)\n");
    printf("8. Нийт үлдэгдэл\n");
    printf("0. Хадгалж гарах\n");
}

void printCard(const Card *c)
{
    int pad = 20 - charCount(c->owner);
    if (pad < 0) {
    pad = 0;
    }
    printf("%5d | %s%*s | %8d | %10d | %s\n",
    c->id, c->owner, pad, "", c->balance, c->spent,
    statusText(c->balance));
}

void printCards(const Card *cards, int n)
{
    int i;
    if (n == 0) {
    printf("Карт бүртгэгдээгүй байна.\n");
    return;
    }
    printf("\n   ID | Эзэмшигч             | Үлдэгдэл | Зарцуулсан | Төлөв\n");
    for (i = 0; i < n; i++) {
    printCard(&cards[i]);
    }
}

/*Үйлдлүүд*/

void addCard(Card *cards, int *n)
{
    Card c;
    if (*n >= MAX_CARDS) {
    printf("Карт дүүрсэн (дээд тал нь %d).\n", MAX_CARDS);
    return;
    }
    c.id = readInt("Картын ID (1-99999): ", 1, 99999);
    if (findById(cards, *n, c.id) != -1) {
    printf("  Алдаа: ийм ID-тай карт байна.\n");
    return;
    }
    readName("Эзэмшигчийн нэр: ", c.owner);
    c.balance = readInt("Эхний үлдэгдэл (0-1000000): ", 0, 1000000);
    c.spent = 0;
    cards[*n] = c;
    (*n)++;
    printf("Карт нэмэгдлээ.\n");
}

void searchById(const Card *cards, int n)
{
    int id = readInt("Хайх ID: ", 1, 99999);
    int idx = findById(cards, n, id);
    if (idx == -1) {
    printf("ID %d-тай карт олдсонгүй.\n", id);
    } else {
    printCard(&cards[idx]);
    }
}

void searchByName(const Card *cards, int n)
{
    char name[NAME_LEN];
    int idx;
    readName("Хайх нэр: ", name);
    idx = findByName(cards, n, name);
    if (idx == -1) {
    printf("'%s' нэртэй карт олдсонгүй.\n", name);
    } else {
    printCard(&cards[idx]);
    }
}

/* Өдрийн суудал: 4 суудал тутам 1 төлбөр */
void recordRides(Card *cards, int n)
{
    int id = readInt("Картын ID: ", 1, 99999);
    int idx = findById(cards, n, id);
    int rides, paid, cost;
    if (idx == -1) {
    printf("ID %d-тай карт олдсонгүй.\n", id);
    return;
    }
    rides = readInt("Өнөөдрийн суудлын тоо (0-100): ", 0, 100);
    paid = (rides + RIDES_PER - 1) / RIDES_PER;
    cost = paid * FARE;
    cards[idx].balance -= cost;
    cards[idx].spent += cost;
    printf("Төлбөр: %d | Үлдэгдэл: %d | Төлөв: %s\n",
    cost, cards[idx].balance, statusText(cards[idx].balance));
}

void rechargeCard(Card *cards, int n)
{
    int id = readInt("Картын ID: ", 1, 99999);
    int idx = findById(cards, n, id);
    int amount;
    if (idx == -1) {
    printf("ID %d-тай карт олдсонгүй.\n", id);
    return;
    }
    amount = readInt("Цэнэглэх дүн (1-1000000): ", 1, 1000000);
    cards[idx].balance += amount;
    printf("Шинэ үлдэгдэл: %d | Төлөв: %s\n",
    cards[idx].balance, statusText(cards[idx].balance));
}


/*Үлдэгдэл өсөх дарааллаар */
void sortByBalance(Card *cards, int n)
{
    int i, j;
    Card tmp;
    for (i = 0; i < n - 1; i++) {
    for (j = 0; j < n - 1 - i; j++) {
    if (cards[j].balance > cards[j + 1].balance) {
    tmp = cards[j];
    cards[j] = cards[j + 1];
    cards[j + 1] = tmp;
    }
    }
    }
    printf("Эрэмбэлэгдлээ.\n");
}

/* Эхлэхэд уншина, файл байхгүй бол 0 карт. */
int loadCards(Card *cards, int max)
{
    FILE *f = fopen(DATA_FILE, "r");
    char line[160];
    int n = 0;
    Card c;
    if (f == NULL) {
    return 0;
    }
    while (n < max && fgets(line, sizeof line, f) != NULL) {
    if (sscanf(line, "%d|%47[^|]|%d|%d",
    &c.id, c.owner, &c.balance, &c.spent) == 4) {
    cards[n++] = c;
    }
    }
    fclose(f);
    return n;
}

/* Гарахдаа хадгална */
void saveCards(const Card *cards, int n)
{
    FILE *f = fopen(DATA_FILE, "w");
    int i;
    if (f == NULL) {
    printf("Алдаа: %s файлд бичиж чадсангүй (data/ хавтас байгаа юу?).\n",
    DATA_FILE);
    return;
    }
    for (i = 0; i < n; i++) {
    fprintf(f, "%d|%s|%d|%d\n",
     cards[i].id, cards[i].owner, cards[i].balance, cards[i].spent);
    }
    fclose(f);
    printf("%d карт хадгалагдлаа.\n", n);
}

int main(void)
{
    Card cards[MAX_CARDS];
    int n = loadCards(cards, MAX_CARDS);
    int choice;

    printf("Файлаас %d карт уншлаа.\n", n);
    do {
    printMenu();
    choice = readInt("Сонголт: ", 0, 8);
    switch (choice) {
    case 1: addCard(cards, &n);          break;
    case 2: printCards(cards, n);        break;
    case 3: searchById(cards, n);        break;
    case 4: searchByName(cards, n);      break;
    case 5: recordRides(cards, n);       break;
    case 6: rechargeCard(cards, n);      break;
    case 7: sortByBalance(cards, n);     break;
    case 8: printf("Нийт үлдэгдэл: %d\n", totalBalance(cards, n)); break;
    }
    } while (choice != 0);
    saveCards(cards, n);
    return 0;
}