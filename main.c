#include <stdio.h>
#include <stdlib.h>    // YENİ: rand() ve srand() için gerekli
#include <time.h>      // YENİ: time(NULL) için gerekli
#include "telemetry.h" // YENİ: telemetry.c içindeki fonksiyonları tanımak için

int main() {
    float batarya_sicakligi;
    int sarj_yuzdesi;
    char kapi_durumu;
    int fren_pedali;
    int secim;         // YENİ: Menüden seçilen 1-5 arası sayıyı tutar
    int c;             // YENİ: Harf girilirse scanf tamponunu temizlemek için

    // YENİ: Her çalıştırmada farklı rastgele ivme/yavaşlama üretmek için
    srand(time(NULL));

    printf("Batarya sıcaklığı: ");
    scanf("%f", &batarya_sicakligi);

    printf("şarj yüzdesi: ");
    scanf("%d", &sarj_yuzdesi);

    printf("kapı durumu A/K: ");
    scanf(" %c", &kapi_durumu);

    printf("fren pedalı: ");
    scanf(" %d", &fren_pedali);

    // YENİ: Her hata bloğuna 'return 0;' eklendi.
    // Böylece güvenlik kontrolü geçilmezse program menüye hiç girmeden kapanır.
    if (batarya_sicakligi < -100.0 || batarya_sicakligi > 200.0) {
        printf("HATA: Mantıksız sıcaklık değeri! (-100 ile 200 arası olmalı)\n");
        return 0;
    }
    else if (sarj_yuzdesi < 0 || sarj_yuzdesi > 100) {
        printf("UYARI: Hatalı sensör verisi! (Şarj 0-100 arası olmalı)\n");
        return 0;
    }
    else if (kapi_durumu != 'A' && kapi_durumu != 'K' && kapi_durumu != 'a' && kapi_durumu != 'k') {
        printf("UYARI: Geçersiz kapı durumu! Sadece 'A' veya 'K' giriniz.\n");
        return 0;
    }
    else if (fren_pedali != 0 && fren_pedali != 1) {
        printf("UYARI: Geçersiz fren pedalı verisi! Sadece 1 veya 0 giriniz.\n");
        return 0;
    }
    else if (batarya_sicakligi > 60.0) {
        printf("KRİTİK HATA: Motor Aşırı Isındı! Sürüş Engellendi.\n");
        return 0;
    }
    else if (sarj_yuzdesi < 10) {
        printf("UYARI: Batarya Kritik Seviyede! Sürüş Başlatılamaz.\n");
        return 0;
    }
    // YENİ: Küçük 'a' girildiğinde de kapı açık uyarısı versin diye eklendi
    else if (kapi_durumu == 'A' || kapi_durumu == 'a') {
        printf("HATA: Kapılar Açık! Lütfen Kapatınız.\n");
        return 0;
    }
    else if (fren_pedali == 0) {
        printf("BİLGİ: Güvenlik için frene basarak tekrar deneyin.\n");
        return 0;
    }
    else {
        printf("BAŞARILI: SİSTEM HAZIR. MOTOR BAŞLATILIYOR...\n\n");
        // YENİ: Başlangıç sıcaklık ve şarjını telemetry.c odasına gönderiyoruz
        sistemi_kur(batarya_sicakligi, sarj_yuzdesi);
    }

    // YENİ: Sürüş simülasyonu sonsuz menü döngüsü
    while (1) {
        printf("\nTUFAN ELEKTROMOBİL SÜRÜŞ SİMÜLASYONU\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme Yap\n");
        printf("4. Anlık Telemetri ve İstatistikleri Oku\n");
        printf("5. Sistemi Kapat\n");
        printf("Seçiminiz: ");

        // YENİ: Kullanıcı sayı yerine harf ('A' gibi) girerse scanf 1 döndürmez.
        // Tamponu temizleyip sonsuz döngüyü önlüyoruz.
        if (scanf("%d", &secim) != 1) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("[UYARI] Geçersiz giriş! Lütfen 1-5 arası bir sayı girin.\n");
            continue;
        }

        switch (secim) {
            case 1:
                gaza_bas();
                break;
            case 2:
                frene_bas();
                break;
            case 3:
                rejen_fren();
                break;
            case 4:
                telemetri_ve_istatistik_yazdir();
                break;
            case 5:
                sistemi_kapat();
                return 0; // Döngüyü kırar ve programı güvenli kapatır
            default:
                printf("[UYARI] Lütfen 1 ile 5 arasında bir seçim yapın.\n");
                break;
        }
    }

    return 0;
}