#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * @struct SyslogNode
 * @brief Syslog kayıtlarını tutan Çift Yönlü Bağlı Liste düğüm yapısı.
 * * Neden Çift Yönlü?
 * Syslog verileri kronolojik sırayla gelir. Hata ayıklama sırasında hem en yeni
 * kayıtlara (sondan başa) hem de en eski kayıtlara (baştan sona) hızlıca
 * erişebilmek için Çift Yönlü Bağlı Liste (Doubly Linked List) tercih edilmiştir.
 */
typedef struct SyslogNode {
    int logID;                 // Her log için benzersiz kimlik numarası
    char timestamp[32];        // Logun oluşma zamanı (Örn: "Oct 24 14:02:01")
    char priority[10];         // Log seviyesi (INFO, WARN, ERROR)
    char message[256];         // Log mesaj içeriği
    struct SyslogNode* next;   // Bir sonraki log düğümüne işaretçi
    struct SyslogNode* prev;   // Bir önceki log düğümüne işaretçi
} SyslogNode;

// Global liste başı ve sonu (Hızlı ekleme için tail tutulmaktadır)
SyslogNode* head = NULL;
SyslogNode* tail = NULL;

/**
 * @brief Yeni bir syslog kaydı oluşturur ve listenin sonuna ekler.
 * @param priority Logun öncelik seviyesi
 * @param msg Log mesajı
 */
void addLogEntry(const char* priority, const char* msg) {
    SyslogNode* newNode = (SyslogNode*)malloc(sizeof(SyslogNode));
    if (!newNode) {
        printf("Bellek tahsis hatasi!\n");
        return;
    }

    static int currentID = 1000;
    newNode->logID = currentID++;

    // Mevcut zamanı al
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(newNode->timestamp, 32, "%b %d %H:%M:%S", timeinfo);

    strncpy(newNode->priority, priority, 10);
    strncpy(newNode->message, msg, 256);

    newNode->next = NULL;

    if (head == NULL) {
        newNode->prev = NULL;
        head = newNode;
        tail = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    printf("[SISTEM] Yeni log eklendi. ID: %d\n", newNode->logID);
}

/**
 * @brief Tüm logları baştan sona (Eskiden Yeniye) listeler.
 */
void displayLogsForward() {
    SyslogNode* current = head;
    printf("\n--- SYSLOG KAYITLARI (KRONOLOJIK) ---\n");
    while (current != NULL) {
        printf("[%s] ID: %d | %s | %s: %s\n",
               current->timestamp, current->logID, current->priority,
               "Mesaj", current->message);
        current = current->next;
    }
}

/**
 * @brief Belleği temizleyerek programı güvenli kapatır.
 */
void freeList() {
    SyslogNode* current = head;
    while (current != NULL) {
        SyslogNode* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    // Örnek Senaryo: Sistem açılış ve hata loglarının simülasyonu
    addLogEntry("INFO", "Sistem baslatildi. Kernel surumu: 5.15.0-generic");
    addLogEntry("WARN", "Disk alani %85 doluluk oranina ulasti.");
    addLogEntry("ERROR", "Veritabani baglantisi koptu! Port: 5432");
    addLogEntry("INFO", "Kullanici 'admin' giris yapti.");

    displayLogsForward();

    freeList();
    return 0;
}