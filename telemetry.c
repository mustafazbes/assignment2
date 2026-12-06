#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

// Modül Seviyesi Durum Değişkenleri (Kapsüllenmiş veriler)
static float hiz = 0.0f;
static int batarya = 0;
static float motor_sicakligi = 20.0f;
static float batarya_sicakligi = 20.0f;

// İşlem geçmişini tutan diziler ve sayaçları
static float hizlanma_kayitlari[MAX_KAYIT];
static float yavaslama_kayitlari[MAX_KAYIT];
static float rejen_kayitlari[MAX_KAYIT];

static int hizlanma_sayaci = 0;
static int yavaslama_sayaci = 0;
static int rejen_sayaci = 0;

// Sıcaklık sınırlarını (20°C alt sınır, 90°C/70°C kritik üst sınır) kontrol eden yardımcı fonksiyon
static void sicaklik_kontrol() {
    if (motor_sicakligi < 20.0f) {
        motor_sicakligi = 20.0f;
    }
    if (batarya_sicakligi < 20.0f) {
        batarya_sicakligi = 20.0f;
    }

    if (motor_sicakligi > 90.0f || batarya_sicakligi > 70.0f) {
        printf("\nKRİTİK HATA: Aşırı Isınma! (Motor: %.1f°C, Batarya: %.1f°C)\n",
               motor_sicakligi, batarya_sicakligi);
        exit(0); // Programı acil kapatır
    }
}

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj) {
    hiz = 0.0f;
    batarya = baslangic_sarj;
    motor_sicakligi = baslangic_sicaklik;
    batarya_sicakligi = baslangic_sicaklik;
    sicaklik_kontrol();
}

void gaza_bas() {
    if (batarya <= 1) {
        printf("[UYARI] Batarya Tükendi! Araç hareket ettirilmedi.\n");
        return;
    }

    // 2.0 ile 10.0 arasında 0.1 adımlı rastgele artış
    float artis = (rand() % 81 + 20) / 10.0f;

    hiz += artis;
    if (hiz > 70.0f) {
        hiz = 70.0f; // Maksimum hız sınırı
    }

    batarya -= 2;
    motor_sicakligi += 5.0f;
    batarya_sicakligi += 2.0f;

    if (hizlanma_sayaci < MAX_KAYIT) {
        hizlanma_kayitlari[hizlanma_sayaci] = artis;
        hizlanma_sayaci++;
    }

    printf("[BİLGİ] Gaza basıldı. Araç %.1f km/s hızlandı. Motor: %.1f°C, Batarya: %.1f°C\n",
           artis, motor_sicakligi, batarya_sicakligi);

    sicaklik_kontrol();
}

void frene_bas() {
    if (hiz <= 0.0f) {
        printf("[UYARI] Araç zaten duruyor (0.0 km/s).\n");
        return;
    }

    // 5.0 ile 15.0 arasında 0.1 adımlı rastgele yavaşlama
    float azalis = (rand() % 101 + 50) / 10.0f;

    hiz -= azalis;
    if (hiz < 0.0f) {
        hiz = 0.0f; // Negatif hız sınırı
    }

    motor_sicakligi -= 3.0f;
    batarya_sicakligi -= 1.0f;

    if (yavaslama_sayaci < MAX_KAYIT) {
        yavaslama_kayitlari[yavaslama_sayaci] = azalis;
        yavaslama_sayaci++;
    }

    printf("[BİLGİ] Frene basıldı. Araç %.1f km/s yavaşladı. Motor: %.1f°C, Batarya: %.1f°C\n",
           azalis, motor_sicakligi, batarya_sicakligi);

    sicaklik_kontrol();
}

void rejen_fren() {
    if (hiz <= 0.0f) {
        printf("[UYARI] Araç duruyorken rejeneratif fren yapılamaz.\n");
        return;
    }

    // 2.0 ile 10.0 arasında 0.1 adımlı rastgele yavaşlama
    float azalis = (rand() % 81 + 20) / 10.0f;

    hiz -= azalis;
    if (hiz < 0.0f) {
        hiz = 0.0f;
    }

    batarya += 1;
    if (batarya > 100) {
        batarya = 100; // %100 taşma sınırı
    }

    motor_sicakligi -= 2.0f;
    batarya_sicakligi += 1.0f;

    if (rejen_sayaci < MAX_KAYIT) {
        rejen_kayitlari[rejen_sayaci] = azalis;
        rejen_sayaci++;
    }

    printf("[BİLGİ] Rejeneratif fren devrede. Araç %.1f km/s yavaşladı. Batarya şarj oluyor.\n", azalis);

    sicaklik_kontrol();
}

void telemetri_ve_istatistik_yazdir() {
    float top_hizlanma = 0.0f, top_yavaslama = 0.0f, top_rejen = 0.0f;

    for (int i = 0; i < hizlanma_sayaci; i++) top_hizlanma += hizlanma_kayitlari[i];
    for (int i = 0; i < yavaslama_sayaci; i++) top_yavaslama += yavaslama_kayitlari[i];
    for (int i = 0; i < rejen_sayaci; i++) top_rejen += rejen_kayitlari[i];

    float ort_hizlanma = (hizlanma_sayaci > 0) ? (top_hizlanma / hizlanma_sayaci) : 0.0f;
    float ort_yavaslama = (yavaslama_sayaci > 0) ? (top_yavaslama / yavaslama_sayaci) : 0.0f;
    float ort_rejen = (rejen_sayaci > 0) ? (top_rejen / rejen_sayaci) : 0.0f;

    printf("\nANLIK TELEMETRİ\n");
    printf("Güncel Hız: %.1f km/s\n", hiz);
    printf("Batarya: %%%d\n", batarya);
    printf("Motor Sıcaklığı: %.1f°C\n", motor_sicakligi);
    printf("Batarya Sıcaklığı: %.1f°C\n", batarya_sicakligi);

    printf("\nSÜRÜŞ İSTATİSTİKLERİ\n");
    printf("Gaza Basma Sayısı: %d (Ortalama Artış: %.2f km/s)\n", hizlanma_sayaci, ort_hizlanma);
    printf("Frene Basma Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n", yavaslama_sayaci, ort_yavaslama);
    printf("Rejeneratif Frenleme Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n", rejen_sayaci, ort_rejen);
}

void sistemi_kapat() {
    printf("\n[BİLGİ] Sistem kapatılıyor... Son Sürüş İstatistikleri:\n");
    telemetri_ve_istatistik_yazdir();
    printf("[BİLGİ] Motor güvenli bir şekilde kapatıldı. İyi günler!\n");
}