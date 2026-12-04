/*  ESP32-C3 Super Mini - ÇAKIR REFERANS CIHAZI premium_wifi7 (KALICI AP / INTERNETSIZ)
 *  Apple Watch Tarzı Premium UI | ST7789 240x240 IPS TFT | SHT45
 *  Bu surumun gelistirilmesinde Claude (Anthropic) destegi kullanilmistir.
 *
 *  DONANIM VE PIN HARITASI (ESP32-C3 Super Mini)
 *  ---------------------------------------------------------------------------
 *  GPIO   | Baglanti                | Aciklama
 *  ---------------------------------------------------------------------------
 *  GPIO0  | TFT BLK (arka isik)     | PWM ile parlaklik (LEDC)
 *  GPIO1  | TFT DC                  | Data / Command
 *  GPIO2  | TFT RES                 | Ekran reset (strapping pini: ekran modulu RES'i
 *         |                         | dusuk tutmuyorsa sorun yok)
 *  GPIO3  | TFT SDA (SPI MOSI)      | SPI veri
 *  GPIO4  | TFT SCL (SPI SCK)       | SPI saat
 *  GPIO5  | SHT45 SDA               | I2C veri
 *  GPIO6  | SHT45 SCL               | I2C saat
 *  GPIO7  | Menu butonu             | Buton ile GND arasi baglanir (INPUT_PULLUP)
 *  GPIO8  | KULLANILMIYOR           | Karttaki mavi LED (strapping pini)
 *  GPIO9  | KULLANILMIYOR           | Karttaki BOOT tusu (strapping pini)
 *  GPIO18 | USB D-                  | Programlama / Serial (USB CDC)
 *  GPIO19 | USB D+                  | Programlama / Serial (USB CDC)
 *  GPIO20 | bos                     | UART0 RX (USB CDC acikken serbest)
 *  GPIO21 | bos                     | UART0 TX (USB CDC acikken serbest)
 *  ---------------------------------------------------------------------------
 *  - SHT45 I2C adresi 0x44, besleme 3.3V. TFT: ST7789 240x240 IPS, CS pini yok (modulde GND'ye bagli).
 *  - Pinleri degistirmek icin sadece asagidaki "namespace Hardware" bolumunu duzenleyin.
 *  - Arduino IDE: "USB CDC On Boot: Enabled", bolum semasi OTA destekli olmali
 *    (ornek: Minimal SPIFFS 1.9MB APP with OTA), Arduino-ESP32 3.x.
 *
 *  YAZAR     : Mehmet ÇAKIR (Claude/Anthropic destegiyle)
 *  TEL       : 0536 328 99 62
 *  URUN      : premium_wifi7  (Wi-Fi AP surumu; Bluetooth surumu ayri urundur: premium ble8)
 *  VERSIYON  : 7.0.1 (onceki numara: V20.0.2 - olcum/kalibrasyon/gecmis/ekran/OTA mantigi AYNEN korundu)
 *  TARIH     : 2026
 *
 *  DEGISIKLIKLER (premium_wifi7 7.0.1):
 *  - DERLEME DUZELTMESI: Arduino-ESP32 3.3 cekirdeginde ESP-IDF'in kendi qrcode.h dosyasi QRCode kutuphanesinin
 *    onune geciyor ve 'QRCode was not declared' hatasi veriyordu. QR uretici (ricmoo/QRCode, MIT) koda gomuldu;
 *    QRCode kutuphanesini kurmak artik GEREKMEZ. QR ciktisi ayni.
 *
 *  DEGISIKLIKLER (premium_wifi7 7.0.0):
 *  - Urun adlandirmasi: Wi-Fi surumu "premium_wifi7", Bluetooth surumu "premium ble8" olarak ayrildi.
 *    Yalnizca isim/surum yazilari degisti; islevsel kod degismedi.
 *
 *  DEGISIKLIKLER (v20.0.2):
 *  - Durum ekraninda Wi-Fi adinin basindaki "AP:" yazisi kaldirildi (sadece ag adi gorunur).
 *  - OTA sifresi ve yonetici (web arayuzu) sifresi: cakir2026. Wi-Fi sifresi kodda varsayilan olarak durur,
 *    web arayuzunden degistirilebilir ve kalici kaydedilir.
 *  - CAPTIVE PORTAL: cihaz kucuk bir DNS sunucusu calistirir; telefon agdaki herhangi bir adresi actiginda
 *    (veya "ag oturum ac" bildirimine dokununca) web arayuzune yonlendirilir. WiFiConfig::CAPTIVE_PORTAL ile kapatilir.
 *  - Yeni ekran: "WEB ARAYUZU" QR'i (http://192.168.4.1). Wi-Fi QR'indan sonra bunu okutup tarayicida acabilirsiniz.
 *    Ekran dongusu: ... > Durum > Wi-Fi QR > Web QR > ...
 *
 *  DEGISIKLIKLER (v20.0.1) - SIFRELER KALICI VE KODDAN AYARLANIR (rastgele uretim KALDIRILDI):
 *  - Wi-Fi adi, Wi-Fi sifresi, yonetici sifresi ve OTA sifresi artik "namespace WiFiConfig" icindeki
 *    sabitlerden (AP_SSID, AP_PASS, ADMIN_PASS, OTA_PASS) okunur. Her acilista AYNIDIR; enerji kesilse de degismez.
 *  - Web arayuzunden degistirilen sifre NVS'e yazilir, geri okunarak dogrulanir ve acilista o kullanilir.
 *    Kodda bir sifreyi degistirip yeniden yuklerseniz KOD DEGERI kazanir (eski web degisikligi otomatik silinir).
 *  - Fabrika ayari: web'den yapilan sifre degisiklikleri silinir, kodtaki degerlere donulur.
 *  - Yonetici sifresi artik ekranda gosterilmez. Wi-Fi QR'i ozel karakterli (; , : " \) ad/sifre icin kacisli uretilir.
 *  - Arduino IDE: Tools > Erase All Flash Before Sketch Upload = "Disabled" olmali (aksi halde her yuklemede
 *    web'den yapilan sifre/ayar degisiklikleri silinir).
 *
 *  DEGISIKLIKLER (v20.0.0) - INTERNET/MODEM GEREKTIRMEYEN KALICI AP SURUMU:
 *  Olcum, kalibrasyon, gecmis kaydi, ekranlar, parlaklik, watchdog ve OTA mantigi DEGISMEDI.
 *  - Cihaz acilinca KALICI SoftAP acar (192.168.4.1), sure dolunca KAPANMAZ. WiFiManager kaldirildi.
 *  - AP adi cihaza ozel: CAKIR_XXXX (XXXX = MAC'in son 2 baytı). AP sifresi ilk acilista RASTGELE uretilir,
 *    NVS'e kaydedilir; web arayuzunden degistirilebilir (8-24 karakter). Sifre ekrandaki QR'a ve yazilarina gomulur.
 *  - Yonetici sifresi ilk acilista RASTGELE uretilir (sabit varsayilan yok). Degistirilene kadar AP/QR ekraninin
 *    en altinda gorunur ve seri monitore yazilir. OTA (/update) sifresi ayri ayarlanabilir; ayarlanmadiysa yonetici
 *    sifresiyle ayni olur (kullanici adi: admin). Fabrika ayarinda tum sifreler yeniden uretilir.
 *  - AP/QR ekrani artik ekran dongusunun kalici bir parcasi (acilista ilk o gosterilir, sonra normal ekranlar,
 *    sonra tekrar QR). Kisa buton basisi ekranlari sirayla gezer, uzun basis oto-donguyu durdurur (eskisi gibi).
 *  - Web sayfasi tamamen internetsiz: Chart.js ve qrcode.js CDN'leri kaldirildi; grafik sayfaya gomulu hafif bir
 *    cizici (MiniChart) ile, rapordaki vCard QR'i ise cihazin kendi /api/qr ucuyla (qrcode.h) uretilir.
 *    Google Fonts kaldirildi (sistem yazi tipi kullanilir).
 *  - SNTP kaldirildi. Saat: acilista 00:00'dan baslar (sari). Web sayfasi acilinca telefonun saatini
 *    GET /api/time (tek kullanimlik nonce) + POST /api/time ile gonderir; cihaz saati ayarlar ve gecmis kayitlarin
 *    zaman damgalarini duzeltir. Ilk senkrondan sonra yeniden esitleme yalnizca yonetici sifresiyle yapilir
 *    (Ayarlar > Saati Esitle).
 *  - "AP Zaman Asimi" ayari artik kullanilmaz (arayuzde gizli, NVS uyumlulugu icin tutuldu).
 *
 *  DEGISIKLIKLER (v19.0.3):
 *  - Watchdog: loop() takilirsa 30 sn sonra cihaz kendini yeniden baslatir (acilis nedeni seri log'a yazilir)
 *  - NTPClient kutuphanesi kaldirildi, ESP32 SNTP kullanilir (engellemez, 3 sunucu, saatlik otomatik yenileme)
 *  - Cevrimdisi saat: internet yokken saat 00:00'dan baslar (sari renk = gecici saat), grafik/kayit calismaya devam eder
 *    Saat alininca kayitlarin zaman damgalari otomatik gercek saate cevrilir
 *
 *  DEGISIKLIKLER (v19.0.2) - calisma mantigi DEGISMEDI:
 *  - Web ayarlarindan ekran parlakligi (%10-%100), NVS'e kaydedilir, aninda uygulanir
 *  - WiFi RSSI global degiskende (g_rssi) tutulur, 2,5 sn'de bir guncellenir
 *  - Turkce/Latin karakter donusumu genisletildi (â,î,û, aksanli harfler, tipografik isaretler)
 *  - QR kodu sessiz bolgesi standarda uygun 4 modul (16 px) yapildi, hata duzeltme MEDIUM
 *
 *  DEGISIKLIKLER (v19.0.1) - calisma mantigi DEGISMEDI, sadece hata duzeltmeleri:
 *  - AP kurulum suresi bitince WiFi kapali, cihaz CEVRIMDISI calisir (internetsiz ortam icin bilincli tasarim korundu)
 *  - 80. port cakismasi giderildi: web sunucu, WiFiManager portali acikken baslatilmaz; portal acikken
 *    ag baglanirsa portal kapatilip web sunucu baslatilir
 *  - NTP gelmeden alinan kayitlarin zaman damgasi (0), saat alininca tahmini olarak duzeltilir
 *  - Nem degeri offset sonrasi 0-100 araligina sinirlandi
 *  - loop() icine kisa bekleme eklendi (CPU/isinma azaltildi)
 *  - Sensor yeniden baglanma denemesi artik 0,5 sn'lik isinma beklemesiyle donguyu bloklamaz
 *  - Fabrika ayarinda grafik ekrani da guncellenir
 *
 *  DEGISIKLIKLER (v19.0.0):
 *  - PIN DEGISIKLIGI: SHT45 SDA=GPIO5, SCL=GPIO6; TFT BLK=GPIO0, DC=GPIO1, RES=GPIO2, SDA(MOSI)=GPIO3,
 *    SCL(SCK)=GPIO4; menu butonu GPIO7 (GPIO8 mavi LED ve GPIO9 BOOT tusu artik kullanilmiyor).
 *    Tum pinler "namespace Hardware" icinde aciklamalariyla tanimli, ustte pin haritasi var.
 *  - Yeni acilis ekrani: ic ice uc dairesel gosterge (mercan/turkuaz/zumrut) acilis adimlarina gore dolar
 *    (ekran, sensor, WiFi, hazir); durum yazisi altta gorunur
 *  - Dairesel gosterge duzeltmesi: halka yukselip dusunce eski deger ucunda kalan piksel izleri giderildi
 *    (uc yuvarlagi/beyaz nokta once arka planla silinir; gercek Adafruit cizim algoritmasiyla test edildi)
 *
 *  DEGISIKLIKLER (v18.1.2):
 *  - Ana ekran (buyuk rakam): ikon + FreeSansBold rakamlar, birim sag ustte; NEM kartina da Min/Maks eklendi
 *    (sicaklik ve nem Min/Maks'i gecmis kayitlardan); sensor hatasi alt seritte kirmizi uyari olarak gosterilir;
 *    kartlar sadece deger degisince yeniden cizilir (titreme yok)
 *  - Sistem durumu: IP adresi buyutuldu (FreeSansBold 12pt), ag adi ve IP uzunluga gore otomatik font secer;
 *    WiFi kutusu buyutuldu, sinyal cubuklari sag ustte, dBm IP satirinin sagina alindi
 *
 *  DEGISIKLIKLER (v18.1.1):
 *  - Derleme duzeltmesi: halka/kart sabitleri WiFiManager'in 'T_R' adiyla cakisiyordu; DIAL_/GCARD_ onekiyle yeniden adlandirildi
 *
 *  DEGISIKLIKLER (v18.1.0):
 *  - Dairesel gosterge ekrani termostat kadrani oldu: dis halka sicaklik, ic ince halka nem,
 *    yuvarlak uclu halkalar, ortada buyuk sicaklik; sicaklik biriminin ("C") kaldirilmasiyla
 *    nem degeri buyutuldu ve damla ikonuyla yazilir. "SICAKLIK/NEM" yazilari kalkti (termometre/damla ikonu)
 *  - Grafik ekrani: alttaki degerler artik ORTALAMA degil ANLIK olcumdur; yanlarinda termometre/damla ikonu,
 *    cizgiler kalin, soluk kilavuz cizgileri, son noktada isaret; grafik sadece yeni kayitta yeniden cizilir
 *  - Renk duzeni web sayfasiyla ayni: sicaklik mercan (#ff6b6b), nem turkuaz (#4ecdc4), zumrut yesil (#10b981)
 *  - Buyuk rakamlar Adafruit GFX FreeSansBold fontlariyla yazilir (daha modern gorunum)
 *
 *  DEGISIKLIKLER (v18.0.0):
 *  - "Forbidden" hatasi giderildi: yonetim islemleri (ayar kaydi, yeniden baslat, fabrika, sifre degistir)
 *    artik ozel baslik/Basic Auth yerine istek govdesindeki yonetici sifresiyle dogrulanir (CSRF'e dayanikli).
 *    Web arayuzu sifreyi sayfa icindeki pencerede sorar, oturum boyunca hatirlar; 5 hatali denemede 1 dk kilit.
 *    Ayarlar penceresine "Sifre Degistir" eklendi. OTA (/update) ayni sifreyle Basic Auth kullanir.
 *  - TFT Sistem Durumu: WiFi kutusunda SSID + IP + sinyal cubuklari/dBm, "SHT45" yerine "SENSOR",
 *    onay (tik) / hata (carpi) ikonlari, Turkce SSID karakterleri ASCII'ye cevrilir, sadece degisen kutu yeniden cizilir
 *  - Dairesel gostergeler: 90 segmentli halka, sadece degisen segmentler cizilir (titreme yok),
 *    olcek etiketleri (min/maks), sensor kopunca halka sonuk, alt durum cubugunda ikonlu STABIL/BEKLE/HATA
 *  - Fabrika ayarinda sifre varsayilana (cakir2026) doner
 *
 *  DEGISIKLIKLER (v17.1.0):
 *  - AP kurulum suresi dolunca WiFi'nin kapatilmasi (mevcut calisma mantigi) KORUNDU
 *  - Zaman: NTP UTC calisir, +3 saat sadece ekranda hesaplanir; web grafik/rapor saatleri dogru
 *  - Gecmis API'si eskiden yeniye siralanir; TFT grafigi ring buffer sirasini dogru okur
 *  - Sensor 3 ardisik okuma hatasinda kopuk sayilir; kopunca degerler NAN (eski deger gosterilmez)
 *  - Ana ekran Min/Maks ve grafik "Ortalama" gercek gecmis kayitlarindan hesaplanir
 *  - Dakika ortalamasi: dolu buffer en eski ornegi atar; gerekli ornek sayisi sensor/kayit araligina uyar
 *  - Web: ayar/yeniden baslat/fabrika POST'lari Basic Auth + X-Requested-With ister, CORS (POST) kapatildi,
 *    OTA ayni sifreyi kullanir (varsayilan kullanici: admin, sifre: cakir2026)
 *  - Ayar degeri sinirlari (sunucu + NVS yukleme); ayar kaydi artik cihazi yeniden baslatmaz
 *  - Kalibrasyon tarihi sadece ofset degisince guncellenir
 *  - Fabrika ayari WiFi kimligini de siler (yanit gonderildikten sonra)
 *  - Portaldan WiFi kaydedilince cihaz yeniden baslar (80. port cakismasi onlenir)
 *  - GOT_IP olayinda sadece bayrak set edilir; NTP loop'ta; basarisizsa 60 sn'de bir tekrar
 *  - TFT: durum cubugu parca parca ve sadece degisince cizilir (titreme), splash tekrar cizilmez,
 *    AP kapaninca kurulum ekraninda kalinmaz, grafikteki "+15" kaydirmasi kaldirildi
 *  - Rapor kalite sutunu firmware kalite bayragindan gelir; Chart.js surumu sabit, CDN yoksa sayfa donmaz
 *
 *  DEGISIKLIKLER (v17.0.0):
 *  - MAIN_DIGITAL ekraninda "SICAKLIK"/"NEM" etiketleri kaldirildi (C/% simgesi
 *    zaten belirtiyor), bosalan alanla buyuk rakamlar genisletildi (font 4->5)
 *  - Min/Max degerleri kucultulup renklendirildi (Min=mavi, Max=turuncu),
 *    onceki surumde size2'de yasanan yatay tasma giderildi
 *  - Yazdirilabilir PDF/servis raporu bastan asagi yeniden duzenlendi:
 *    - Bilgi kutusu flex yerine CSS Grid ile yeniden yazildi (yazdirma
 *      sayfalamasinda flex'in neden oldugu ust uste binme sorunu giderildi)
 *    - Tum renkler siyah-beyaz lazer yazicida da okunakli olacak sekilde
 *      koyulastirildi (acik gri metinler kaldirildi, yapisal cizgiler haric)
 *    - Notlar bolumu gercek bir kutu gorunumune kavustu (kenarlik, satir
 *      sarma), uzun metinlerde tasma/duzensizlik kalmadi
 *    - Rapor bilgi kutusunun sagina iletisim bilgisini (vCard) tasiyan bir
 *      QR kod eklendi - taranan telefon dogrudan rehbere kaydeder
 *    - Imza alaninin ortasina "Kase" kutusu eklendi (3 sutunlu duzen)
 *    - Alt kosede sayfa numarasi ("Sayfa 1/1") eklendi
 *    - Tablo "Durum" sutunu yerine notr "Gecerli"/"Eksik" ifadesi kullanildi
 *    - Iletisim bilgileri REPORT_CONTACT adinda tek bir JS nesnesinden
 *      yonetiliyor (hem footer hem QR kod ayni kaynaktan besleniyor)
 *
 *  ONCEKI SURUM NOTLARI (v16.0.1):
 *  - Adafruit_ST7789 constructor parametre sirasi duzeltildi (cs,dc,rst)
 *  - SPI_MODE0 yerine bu panelde calisan SPI_MODE3 kullaniliyor
 *  - TFT ekranda tam-siyah "flas" (titreme) giderildi: statik cerceve sadece
 *    ekran degisiminde, dinamik degerler kucuk bolgesel temizlik ile ciziliyor
 *  - Tum ekran yazi boyutlari buyutuldu (okunabilirlik icin size1 -> size2)
 *  - DUAL_GAUGE dairesel gostergeler buyutuldu (r:55->63, deger fontu 2->3)
 *  - MAIN_DIGITAL buyuk sicaklik/nem degerleri buyutuldu (font 3->4)
 *  - Sensor koptugunda TFT'de gorsel uyari (kirmizi yanip sonen nokta + kirmizi deger)
 *  - Grafik ekranina renk lejandi + Y-ekseni min/max etiketleri eklendi,
 *    alt "Ortalama" degerleri buyutuldu
 *  - WiFi sinyal gucu artik gercek RSSI'ye gore 1-5 cubuk gosteriyor
 *  - Yeni AP_INFO ekrani: AP kurulum modunda QR kod (dogrudan WiFi baglanti)
 *    + SSID/sifre/IP bilgisi; AP modunda MAIN_DIGITAL ile 9sn'de bir donusuyor
 *  - Fiziksel buton (v19: GPIO7) ile manuel ekran degisimi (kisa basis) ve
 *    otomatik donguyu duraklatma (uzun basis >1sn)
 *  - Web arayuzunden hangi ekranlarin donguye girecegi secilebiliyor
 *    (en az bir ekran secili kalmak zorunda)
 *  - "Kalibrasyon: Aktif" sabit/yanlis bilgilendirici yazisi kaldirildi
 *  - WiFi.setAutoReconnect(true) + WiFi.persistent(true) eklendi (baglanti
 *    kesilirse otomatik yeniden baglanma denemesi)
 *
 *  ONCEKI SURUM NOTLARI (v15.1 STABLE):
 *  - std::vector kaldirildi, statik ring buffer kullaniliyor (heap fragmentasyonu onlendi)
 *  - ESP32-C3 FSPI kullanimi duzeltildi (HSPI sembolu C3'te yoktu)
 *  - LEDC API Core 3.0+ uyumlu hale getirildi (ledcAttach)
 *  - String concatenation yerine snprintf/printf kullanildi
 *  - Web handler response flush eklendi (restart oncesi client timeout onlendi)
 *  - DynamicJsonDocument boyutlari optimize edildi
 *  - WiFiManager gereksiz restart kaldirildi
 *  - OTA sifresi guclendirildi (uretim ortami icin Preferences'tan okunmali)
 */

// ============================================================================
// BOLUM 1: EKRAN KONFIGURASYONU
// ============================================================================

#define EKRAN_ST7789_240

// ============================================================================
// BOLUM 2: KUTUPHANELER
// ============================================================================

// Urun kimligi (ekran, seri log ve web raporunda kullanilir)
#define FW_PRODUCT   "premium_wifi7"
#define FW_VERSION   "7.0.1"

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <HTTPUpdateServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_SHT4x.h>
#include <time.h>
#include <esp_task_wdt.h>
#include <esp_system.h>
#include <sys/time.h>
#include <esp_mac.h>
#include <esp_random.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <SPI.h>
#include <Adafruit_ST7789.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <cmath>
#include <driver/ledc.h>

// ============================================================================
// GOMULU QR KOD URETICI (ricmoo/QRCode 0.0.1, MIT lisansi - lisans metni asagida)
// Neden gomulu: Arduino-ESP32 3.3+ cekirdeginde ESP-IDF'in kendi "qrcode.h" dosyasi
// kutuphane yoneticisindeki QRCode kutuphanesinin onune geciyor ve derleme hatasi veriyor.
// Kod bir isim alani (czqr) icinde oldugundan hicbir kutuphaneyle cakismaz; ayrica
// QRCode kutuphanesini kurmaniz GEREKMEZ.
// ============================================================================
/**
 * The MIT License (MIT)
 *
 * This library is written and maintained by Richard Moore.
 * Major parts were derived from Project Nayuki's library.
 *
 * Copyright (c) 2017 Richard Moore     (https://github.com/ricmoo/QRCode)
 * Copyright (c) 2017 Project Nayuki    (https://www.nayuki.io/page/qr-code-generator-library)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#define CZQR_LOCK_VERSION 0
namespace czqr {
// QR Code Format Encoding
constexpr uint8_t MODE_NUMERIC = 0, MODE_ALPHANUMERIC = 1, MODE_BYTE = 2;
// Error Correction Code Levels
constexpr uint8_t ECC_LOW = 0, ECC_MEDIUM = 1, ECC_QUARTILE = 2, ECC_HIGH = 3;
typedef struct QRCode {
    uint8_t version;
    uint8_t size;
    uint8_t ecc;
    uint8_t mode;
    uint8_t mask;
    uint8_t *modules;
} QRCode;



#if CZQR_LOCK_VERSION == 0

static const uint16_t NUM_ERROR_CORRECTION_CODEWORDS[4][40] = {
    // 1,  2,  3,  4,  5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,   25,   26,   27,   28,   29,   30,   31,   32,   33,   34,   35,   36,   37,   38,   39,   40    Error correction level
    { 10, 16, 26, 36, 48,  64,  72,  88, 110, 130, 150, 176, 198, 216, 240, 280, 308, 338, 364, 416, 442, 476, 504, 560,  588,  644,  700,  728,  784,  812,  868,  924,  980, 1036, 1064, 1120, 1204, 1260, 1316, 1372},  // Medium
    {  7, 10, 15, 20, 26,  36,  40,  48,  60,  72,  80,  96, 104, 120, 132, 144, 168, 180, 196, 224, 224, 252, 270, 300,  312,  336,  360,  390,  420,  450,  480,  510,  540,  570,  570,  600,  630,  660,  720,  750},  // Low
    { 17, 28, 44, 64, 88, 112, 130, 156, 192, 224, 264, 308, 352, 384, 432, 480, 532, 588, 650, 700, 750, 816, 900, 960, 1050, 1110, 1200, 1260, 1350, 1440, 1530, 1620, 1710, 1800, 1890, 1980, 2100, 2220, 2310, 2430},  // High
    { 13, 22, 36, 52, 72,  96, 108, 132, 160, 192, 224, 260, 288, 320, 360, 408, 448, 504, 546, 600, 644, 690, 750, 810,  870,  952, 1020, 1050, 1140, 1200, 1290, 1350, 1440, 1530, 1590, 1680, 1770, 1860, 1950, 2040},  // Quartile
};

static const uint8_t NUM_ERROR_CORRECTION_BLOCKS[4][40] = {
    // Version: (note that index 0 is for padding, and is set to an illegal value)
    // 1, 2, 3, 4, 5, 6, 7, 8, 9,10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40    Error correction level
    {  1, 1, 1, 2, 2, 4, 4, 4, 5, 5,  5,  8,  9,  9, 10, 10, 11, 13, 14, 16, 17, 17, 18, 20, 21, 23, 25, 26, 28, 29, 31, 33, 35, 37, 38, 40, 43, 45, 47, 49},  // Medium
    {  1, 1, 1, 1, 1, 2, 2, 2, 2, 4,  4,  4,  4,  4,  6,  6,  6,  6,  7,  8,  8,  9,  9, 10, 12, 12, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 21, 22, 24, 25},  // Low
    {  1, 1, 2, 4, 4, 4, 5, 6, 8, 8, 11, 11, 16, 16, 18, 16, 19, 21, 25, 25, 25, 34, 30, 32, 35, 37, 40, 42, 45, 48, 51, 54, 57, 60, 63, 66, 70, 74, 77, 81},  // High
    {  1, 1, 2, 2, 4, 4, 6, 6, 8, 8,  8, 10, 12, 16, 12, 17, 16, 18, 21, 20, 23, 23, 25, 27, 29, 34, 34, 35, 38, 40, 43, 45, 48, 51, 53, 56, 59, 62, 65, 68},  // Quartile
};

static const uint16_t NUM_RAW_DATA_MODULES[40] = {
    //  1,   2,   3,   4,    5,    6,    7,    8,    9,   10,   11,   12,   13,   14,   15,   16,   17,
      208, 359, 567, 807, 1079, 1383, 1568, 1936, 2336, 2768, 3232, 3728, 4256, 4651, 5243, 5867, 6523,
    //   18,   19,   20,   21,    22,    23,    24,    25,   26,    27,     28,    29,    30,    31,
       7211, 7931, 8683, 9252, 10068, 10916, 11796, 12708, 13652, 14628, 15371, 16411, 17483, 18587,
    //    32,    33,    34,    35,    36,    37,    38,    39,    40
       19723, 20891, 22091, 23008, 24272, 25568, 26896, 28256, 29648
};

// @TODO: Put other CZQR_LOCK_VERSIONS here
#elif CZQR_LOCK_VERSION == 3

static const int16_t NUM_ERROR_CORRECTION_CODEWORDS[4] = {
    26, 15, 44, 36
};

static const int8_t NUM_ERROR_CORRECTION_BLOCKS[4] = {
    1, 1, 2, 2
};

static const uint16_t NUM_RAW_DATA_MODULES = 567;

#else

#error Unsupported CZQR_LOCK_VERSION (add it...)

#endif


static int max(int a, int b) {
    if (a > b) { return a; }
    return b;
}

/*
static int abs(int value) {
    if (value < 0) { return -value; }
    return value;
}
*/



static int8_t getAlphanumeric(char c) {
    
    if (c >= '0' && c <= '9') { return (c - '0'); }
    if (c >= 'A' && c <= 'Z') { return (c - 'A' + 10); }
    
    switch (c) {
        case ' ': return 36;
        case '$': return 37;
        case '%': return 38;
        case '*': return 39;
        case '+': return 40;
        case '-': return 41;
        case '.': return 42;
        case '/': return 43;
        case ':': return 44;
    }
    
    return -1;
}

static bool isAlphanumeric(const char *text, uint16_t length) {
    while (length != 0) {
        if (getAlphanumeric(text[--length]) == -1) { return false; }
    }
    return true;
}


static bool isNumeric(const char *text, uint16_t length) {
    while (length != 0) {
        char c = text[--length];
        if (c < '0' || c > '9') { return false; }
    }
    return true;
}



// We store the following tightly packed (less 8) in modeInfo
//               <=9  <=26  <= 40
// NUMERIC      ( 10,   12,    14);
// ALPHANUMERIC (  9,   11,    13);
// BYTE         (  8,   16,    16);
static char getModeBits(uint8_t version, uint8_t mode) {
    // Note: We use 15 instead of 16; since 15 doesn't exist and we cannot store 16 (8 + 8) in 3 bits
    // hex(int("".join(reversed([('00' + bin(x - 8)[2:])[-3:] for x in [10, 9, 8, 12, 11, 15, 14, 13, 15]])), 2))
    unsigned int modeInfo = 0x7bbb80a;
    
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION > 9
    if (version > 9) { modeInfo >>= 9; }
#endif
    
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION > 26
    if (version > 26) { modeInfo >>= 9; }
#endif
    
    char result = 8 + ((modeInfo >> (3 * mode)) & 0x07);
    if (result == 15) { result = 16; }
    
    return result;
}



typedef struct BitBucket {
    uint32_t bitOffsetOrWidth;
    uint16_t capacityBytes;
    uint8_t *data;
} BitBucket;

/*
*/

static uint16_t bb_getGridSizeBytes(uint8_t size) {
    return (((size * size) + 7) / 8);
}

static uint16_t bb_getBufferSizeBytes(uint32_t bits) {
    return ((bits + 7) / 8);
}

static void bb_initBuffer(BitBucket *bitBuffer, uint8_t *data, int32_t capacityBytes) {
    bitBuffer->bitOffsetOrWidth = 0;
    bitBuffer->capacityBytes = capacityBytes;
    bitBuffer->data = data;
    
    memset(data, 0, bitBuffer->capacityBytes);
}

static void bb_initGrid(BitBucket *bitGrid, uint8_t *data, uint8_t size) {
    bitGrid->bitOffsetOrWidth = size;
    bitGrid->capacityBytes = bb_getGridSizeBytes(size);
    bitGrid->data = data;

    memset(data, 0, bitGrid->capacityBytes);
}

static void bb_appendBits(BitBucket *bitBuffer, uint32_t val, uint8_t length) {
    uint32_t offset = bitBuffer->bitOffsetOrWidth;
    for (int8_t i = length - 1; i >= 0; i--, offset++) {
        bitBuffer->data[offset >> 3] |= ((val >> i) & 1) << (7 - (offset & 7));
    }
    bitBuffer->bitOffsetOrWidth = offset;
}
/*
*/
static void bb_setBit(BitBucket *bitGrid, uint8_t x, uint8_t y, bool on) {
    uint32_t offset = y * bitGrid->bitOffsetOrWidth + x;
    uint8_t mask = 1 << (7 - (offset & 0x07));
    if (on) {
        bitGrid->data[offset >> 3] |= mask;
    } else {
        bitGrid->data[offset >> 3] &= ~mask;
    }
}

static void bb_invertBit(BitBucket *bitGrid, uint8_t x, uint8_t y, bool invert) {
    uint32_t offset = y * bitGrid->bitOffsetOrWidth + x;
    uint8_t mask = 1 << (7 - (offset & 0x07));
    bool on = ((bitGrid->data[offset >> 3] & (1 << (7 - (offset & 0x07)))) != 0);
    if (on ^ invert) {
        bitGrid->data[offset >> 3] |= mask;
    } else {
        bitGrid->data[offset >> 3] &= ~mask;
    }
}

static bool bb_getBit(BitBucket *bitGrid, uint8_t x, uint8_t y) {
    uint32_t offset = y * bitGrid->bitOffsetOrWidth + x;
    return (bitGrid->data[offset >> 3] & (1 << (7 - (offset & 0x07)))) != 0;
}



// XORs the data modules in this QR Code with the given mask pattern. Due to XOR's mathematical
// properties, calling applyMask(m) twice with the same value is equivalent to no change at all.
// This means it is possible to apply a mask, undo it, and try another mask. Note that a final
// well-formed QR Code symbol needs exactly one mask applied (not zero, not two, etc.).
static void applyMask(BitBucket *modules, BitBucket *isFunction, uint8_t mask) {
    uint8_t size = modules->bitOffsetOrWidth;
    
    for (uint8_t y = 0; y < size; y++) {
        for (uint8_t x = 0; x < size; x++) {
            if (bb_getBit(isFunction, x, y)) { continue; }
            
            bool invert = 0;
            switch (mask) {
                case 0:  invert = (x + y) % 2 == 0;                    break;
                case 1:  invert = y % 2 == 0;                          break;
                case 2:  invert = x % 3 == 0;                          break;
                case 3:  invert = (x + y) % 3 == 0;                    break;
                case 4:  invert = (x / 3 + y / 2) % 2 == 0;            break;
                case 5:  invert = x * y % 2 + x * y % 3 == 0;          break;
                case 6:  invert = (x * y % 2 + x * y % 3) % 2 == 0;    break;
                case 7:  invert = ((x + y) % 2 + x * y % 3) % 2 == 0;  break;
            }
            bb_invertBit(modules, x, y, invert);
        }
    }
}

static void setFunctionModule(BitBucket *modules, BitBucket *isFunction, uint8_t x, uint8_t y, bool on) {
    bb_setBit(modules, x, y, on);
    bb_setBit(isFunction, x, y, true);
}

// Draws a 9*9 finder pattern including the border separator, with the center module at (x, y).
static void drawFinderPattern(BitBucket *modules, BitBucket *isFunction, uint8_t x, uint8_t y) {
    uint8_t size = modules->bitOffsetOrWidth;

    for (int8_t i = -4; i <= 4; i++) {
        for (int8_t j = -4; j <= 4; j++) {
            uint8_t dist = max(abs(i), abs(j));  // Chebyshev/infinity norm
            int16_t xx = x + j, yy = y + i;
            if (0 <= xx && xx < size && 0 <= yy && yy < size) {
                setFunctionModule(modules, isFunction, xx, yy, dist != 2 && dist != 4);
            }
        }
    }
}

// Draws a 5*5 alignment pattern, with the center module at (x, y).
static void drawAlignmentPattern(BitBucket *modules, BitBucket *isFunction, uint8_t x, uint8_t y) {
    for (int8_t i = -2; i <= 2; i++) {
        for (int8_t j = -2; j <= 2; j++) {
            setFunctionModule(modules, isFunction, x + j, y + i, max(abs(i), abs(j)) != 1);
        }
    }
}

// Draws two copies of the format bits (with its own error correction code)
// based on the given mask and this object's error correction level field.
static void drawFormatBits(BitBucket *modules, BitBucket *isFunction, uint8_t ecc, uint8_t mask) {
    
    uint8_t size = modules->bitOffsetOrWidth;

    // Calculate error correction code and pack bits
    uint32_t data = ecc << 3 | mask;  // errCorrLvl is uint2, mask is uint3
    uint32_t rem = data;
    for (int i = 0; i < 10; i++) {
        rem = (rem << 1) ^ ((rem >> 9) * 0x537);
    }
    
    data = data << 10 | rem;
    data ^= 0x5412;  // uint15
    
    // Draw first copy
    for (uint8_t i = 0; i <= 5; i++) {
        setFunctionModule(modules, isFunction, 8, i, ((data >> i) & 1) != 0);
    }
    
    setFunctionModule(modules, isFunction, 8, 7, ((data >> 6) & 1) != 0);
    setFunctionModule(modules, isFunction, 8, 8, ((data >> 7) & 1) != 0);
    setFunctionModule(modules, isFunction, 7, 8, ((data >> 8) & 1) != 0);
    
    for (int8_t i = 9; i < 15; i++) {
        setFunctionModule(modules, isFunction, 14 - i, 8, ((data >> i) & 1) != 0);
    }
    
    // Draw second copy
    for (int8_t i = 0; i <= 7; i++) {
        setFunctionModule(modules, isFunction, size - 1 - i, 8, ((data >> i) & 1) != 0);
    }
    
    for (int8_t i = 8; i < 15; i++) {
        setFunctionModule(modules, isFunction, 8, size - 15 + i, ((data >> i) & 1) != 0);
    }
    
    setFunctionModule(modules, isFunction, 8, size - 8, true);
}


// Draws two copies of the version bits (with its own error correction code),
// based on this object's version field (which only has an effect for 7 <= version <= 40).
static void drawVersion(BitBucket *modules, BitBucket *isFunction, uint8_t version) {
    
    int8_t size = modules->bitOffsetOrWidth;

#if CZQR_LOCK_VERSION != 0 && CZQR_LOCK_VERSION < 7
    return;
    
#else
    if (version < 7) { return; }
    
    // Calculate error correction code and pack bits
    uint32_t rem = version;  // version is uint6, in the range [7, 40]
    for (uint8_t i = 0; i < 12; i++) {
        rem = (rem << 1) ^ ((rem >> 11) * 0x1F25);
    }
    
    uint32_t data = version << 12 | rem;  // uint18
    
    // Draw two copies
    for (uint8_t i = 0; i < 18; i++) {
        bool bit = ((data >> i) & 1) != 0;
        uint8_t a = size - 11 + i % 3, b = i / 3;
        setFunctionModule(modules, isFunction, a, b, bit);
        setFunctionModule(modules, isFunction, b, a, bit);
    }
    
#endif
}

static void drawFunctionPatterns(BitBucket *modules, BitBucket *isFunction, uint8_t version, uint8_t ecc) {
    
    uint8_t size = modules->bitOffsetOrWidth;

    // Draw the horizontal and vertical timing patterns
    for (uint8_t i = 0; i < size; i++) {
        setFunctionModule(modules, isFunction, 6, i, i % 2 == 0);
        setFunctionModule(modules, isFunction, i, 6, i % 2 == 0);
    }
    
    // Draw 3 finder patterns (all corners except bottom right; overwrites some timing modules)
    drawFinderPattern(modules, isFunction, 3, 3);
    drawFinderPattern(modules, isFunction, size - 4, 3);
    drawFinderPattern(modules, isFunction, 3, size - 4);
    
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION > 1

    if (version > 1) {

        // Draw the numerous alignment patterns
        
        uint8_t alignCount = version / 7 + 2;
        uint8_t step;
        if (version != 32) {
            step = (version * 4 + alignCount * 2 + 1) / (2 * alignCount - 2) * 2;  // ceil((size - 13) / (2*numAlign - 2)) * 2
        } else { // C-C-C-Combo breaker!
            step = 26;
        }
        
        uint8_t alignPositionIndex = alignCount - 1;
        uint8_t alignPosition[alignCount];
        
        alignPosition[0] = 6;
        
        uint8_t size = version * 4 + 17;
        for (uint8_t i = 0, pos = size - 7; i < alignCount - 1; i++, pos -= step) {
            alignPosition[alignPositionIndex--] = pos;
        }
        
        for (uint8_t i = 0; i < alignCount; i++) {
            for (uint8_t j = 0; j < alignCount; j++) {
                if ((i == 0 && j == 0) || (i == 0 && j == alignCount - 1) || (i == alignCount - 1 && j == 0)) {
                    continue;  // Skip the three finder corners
                } else {
                    drawAlignmentPattern(modules, isFunction, alignPosition[i], alignPosition[j]);
                }
            }
        }
    }
    
#endif
    
    // Draw configuration data
    drawFormatBits(modules, isFunction, ecc, 0);  // Dummy mask value; overwritten later in the constructor
    drawVersion(modules, isFunction, version);
}


// Draws the given sequence of 8-bit codewords (data and error correction) onto the entire
// data area of this QR Code symbol. Function modules need to be marked off before this is called.
static void drawCodewords(BitBucket *modules, BitBucket *isFunction, BitBucket *codewords) {
    
    uint32_t bitLength = codewords->bitOffsetOrWidth;
    uint8_t *data = codewords->data;
    
    uint8_t size = modules->bitOffsetOrWidth;
    
    // Bit index into the data
    uint32_t i = 0;
    
    // Do the funny zigzag scan
    for (int16_t right = size - 1; right >= 1; right -= 2) {  // Index of right column in each column pair
        if (right == 6) { right = 5; }
        
        for (uint8_t vert = 0; vert < size; vert++) {  // Vertical counter
            for (int j = 0; j < 2; j++) {
                uint8_t x = right - j;  // Actual x coordinate
                bool upwards = ((right & 2) == 0) ^ (x < 6);
                uint8_t y = upwards ? size - 1 - vert : vert;  // Actual y coordinate
                if (!bb_getBit(isFunction, x, y) && i < bitLength) {
                    bb_setBit(modules, x, y, ((data[i >> 3] >> (7 - (i & 7))) & 1) != 0);
                    i++;
                }
                // If there are any remainder bits (0 to 7), they are already
                // set to 0/false/white when the grid of modules was initialized
            }
        }
    }
}




#define PENALTY_N1      3
#define PENALTY_N2      3
#define PENALTY_N3     40
#define PENALTY_N4     10

// Calculates and returns the penalty score based on state of this QR Code's current modules.
// This is used by the automatic mask choice algorithm to find the mask pattern that yields the lowest score.
// @TODO: This can be optimized by working with the bytes instead of bits.
static uint32_t getPenaltyScore(BitBucket *modules) {
    uint32_t result = 0;
    
    uint8_t size = modules->bitOffsetOrWidth;
    
    // Adjacent modules in row having same color
    for (uint8_t y = 0; y < size; y++) {
        
        bool colorX = bb_getBit(modules, 0, y);
        for (uint8_t x = 1, runX = 1; x < size; x++) {
            bool cx = bb_getBit(modules, x, y);
            if (cx != colorX) {
                colorX = cx;
                runX = 1;
                
            } else {
                runX++;
                if (runX == 5) {
                    result += PENALTY_N1;
                } else if (runX > 5) {
                    result++;
                }
            }
        }
    }
    
    // Adjacent modules in column having same color
    for (uint8_t x = 0; x < size; x++) {
        bool colorY = bb_getBit(modules, x, 0);
        for (uint8_t y = 1, runY = 1; y < size; y++) {
            bool cy = bb_getBit(modules, x, y);
            if (cy != colorY) {
                colorY = cy;
                runY = 1;
            } else {
                runY++;
                if (runY == 5) {
                    result += PENALTY_N1;
                } else if (runY > 5) {
                    result++;
                }
            }
        }
    }
    
    uint16_t black = 0;
    for (uint8_t y = 0; y < size; y++) {
        uint16_t bitsRow = 0, bitsCol = 0;
        for (uint8_t x = 0; x < size; x++) {
            bool color = bb_getBit(modules, x, y);

            // 2*2 blocks of modules having same color
            if (x > 0 && y > 0) {
                bool colorUL = bb_getBit(modules, x - 1, y - 1);
                bool colorUR = bb_getBit(modules, x, y - 1);
                bool colorL = bb_getBit(modules, x - 1, y);
                if (color == colorUL && color == colorUR && color == colorL) {
                    result += PENALTY_N2;
                }
            }

            // Finder-like pattern in rows and columns
            bitsRow = ((bitsRow << 1) & 0x7FF) | color;
            bitsCol = ((bitsCol << 1) & 0x7FF) | bb_getBit(modules, y, x);

            // Needs 11 bits accumulated
            if (x >= 10) {
                if (bitsRow == 0x05D || bitsRow == 0x5D0) {
                    result += PENALTY_N3;
                }
                if (bitsCol == 0x05D || bitsCol == 0x5D0) {
                    result += PENALTY_N3;
                }
            }

            // Balance of black and white modules
            if (color) { black++; }
        }
    }

    // Find smallest k such that (45-5k)% <= dark/total <= (55+5k)%
    uint16_t total = size * size;
    for (uint16_t k = 0; black * 20 < (9 - k) * total || black * 20 > (11 + k) * total; k++) {
        result += PENALTY_N4;
    }
    
    return result;
}



static uint8_t rs_multiply(uint8_t x, uint8_t y) {
    // Russian peasant multiplication
    // See: https://en.wikipedia.org/wiki/Ancient_Egyptian_multiplication
    uint16_t z = 0;
    for (int8_t i = 7; i >= 0; i--) {
        z = (z << 1) ^ ((z >> 7) * 0x11D);
        z ^= ((y >> i) & 1) * x;
    }
    return z;
}

static void rs_init(uint8_t degree, uint8_t *coeff) {
    memset(coeff, 0, degree);
    coeff[degree - 1] = 1;
    
    // Compute the product polynomial (x - r^0) * (x - r^1) * (x - r^2) * ... * (x - r^{degree-1}),
    // drop the highest term, and store the rest of the coefficients in order of descending powers.
    // Note that r = 0x02, which is a generator element of this field GF(2^8/0x11D).
    uint16_t root = 1;
    for (uint8_t i = 0; i < degree; i++) {
        // Multiply the current product by (x - r^i)
        for (uint8_t j = 0; j < degree; j++) {
            coeff[j] = rs_multiply(coeff[j], root);
            if (j + 1 < degree) {
                coeff[j] ^= coeff[j + 1];
            }
        }
        root = (root << 1) ^ ((root >> 7) * 0x11D);  // Multiply by 0x02 mod GF(2^8/0x11D)
    }
}

static void rs_getRemainder(uint8_t degree, uint8_t *coeff, uint8_t *data, uint8_t length, uint8_t *result, uint8_t stride) {
    // Compute the remainder by performing polynomial division
    
    //for (uint8_t i = 0; i < degree; i++) { result[] = 0; }
    //memset(result, 0, degree);
    
    for (uint8_t i = 0; i < length; i++) {
        uint8_t factor = data[i] ^ result[0];
        for (uint8_t j = 1; j < degree; j++) {
            result[(j - 1) * stride] = result[j * stride];
        }
        result[(degree - 1) * stride] = 0;
        
        for (uint8_t j = 0; j < degree; j++) {
            result[j * stride] ^= rs_multiply(coeff[j], factor);
        }
    }
}




static int8_t encodeDataCodewords(BitBucket *dataCodewords, const uint8_t *text, uint16_t length, uint8_t version) {
    int8_t mode = MODE_BYTE;
    
    if (isNumeric((char*)text, length)) {
        mode = MODE_NUMERIC;
        bb_appendBits(dataCodewords, 1 << MODE_NUMERIC, 4);
        bb_appendBits(dataCodewords, length, getModeBits(version, MODE_NUMERIC));

        uint16_t accumData = 0;
        uint8_t accumCount = 0;
        for (uint16_t i = 0; i < length; i++) {
            accumData = accumData * 10 + ((char)(text[i]) - '0');
            accumCount++;
            if (accumCount == 3) {
                bb_appendBits(dataCodewords, accumData, 10);
                accumData = 0;
                accumCount = 0;
            }
        }
        
        // 1 or 2 digits remaining
        if (accumCount > 0) {
            bb_appendBits(dataCodewords, accumData, accumCount * 3 + 1);
        }
        
    } else if (isAlphanumeric((char*)text, length)) {
        mode = MODE_ALPHANUMERIC;
        bb_appendBits(dataCodewords, 1 << MODE_ALPHANUMERIC, 4);
        bb_appendBits(dataCodewords, length, getModeBits(version, MODE_ALPHANUMERIC));

        uint16_t accumData = 0;
        uint8_t accumCount = 0;
        for (uint16_t i = 0; i  < length; i++) {
            accumData = accumData * 45 + getAlphanumeric((char)(text[i]));
            accumCount++;
            if (accumCount == 2) {
                bb_appendBits(dataCodewords, accumData, 11);
                accumData = 0;
                accumCount = 0;
            }
        }
        
        // 1 character remaining
        if (accumCount > 0) {
            bb_appendBits(dataCodewords, accumData, 6);
        }
        
    } else {
        bb_appendBits(dataCodewords, 1 << MODE_BYTE, 4);
        bb_appendBits(dataCodewords, length, getModeBits(version, MODE_BYTE));
        for (uint16_t i = 0; i < length; i++) {
            bb_appendBits(dataCodewords, (char)(text[i]), 8);
        }
    }
    
    //bb_setBits(dataCodewords, length, 4, getModeBits(version, mode));
    
    return mode;
}

static void performErrorCorrection(uint8_t version, uint8_t ecc, BitBucket *data) {
    
    // See: http://www.thonky.com/qr-code-tutorial/structure-final-message
    
#if CZQR_LOCK_VERSION == 0
    uint8_t numBlocks = NUM_ERROR_CORRECTION_BLOCKS[ecc][version - 1];
    uint16_t totalEcc = NUM_ERROR_CORRECTION_CODEWORDS[ecc][version - 1];
    uint16_t moduleCount = NUM_RAW_DATA_MODULES[version - 1];
#else
    uint8_t numBlocks = NUM_ERROR_CORRECTION_BLOCKS[ecc];
    uint16_t totalEcc = NUM_ERROR_CORRECTION_CODEWORDS[ecc];
    uint16_t moduleCount = NUM_RAW_DATA_MODULES;
#endif
    
    uint8_t blockEccLen = totalEcc / numBlocks;
    uint8_t numShortBlocks = numBlocks - moduleCount / 8 % numBlocks;
    uint8_t shortBlockLen = moduleCount / 8 / numBlocks;
    
    uint8_t shortDataBlockLen = shortBlockLen - blockEccLen;
    
    uint8_t result[data->capacityBytes];
    memset(result, 0, sizeof(result));
    
    uint8_t coeff[blockEccLen];
    rs_init(blockEccLen, coeff);
    
    uint16_t offset = 0;
    uint8_t *dataBytes = data->data;
    
    
    // Interleave all short blocks
    for (uint8_t i = 0; i < shortDataBlockLen; i++) {
        uint16_t index = i;
        uint8_t stride = shortDataBlockLen;
        for (uint8_t blockNum = 0; blockNum < numBlocks; blockNum++) {
            result[offset++] = dataBytes[index];
            
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION >= 5
            if (blockNum == numShortBlocks) { stride++; }
#endif
            index += stride;
        }
    }
    
    // Version less than 5 only have short blocks
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION >= 5
    {
        // Interleave long blocks
        uint16_t index = shortDataBlockLen * (numShortBlocks + 1);
        uint8_t stride = shortDataBlockLen;
        for (uint8_t blockNum = 0; blockNum < numBlocks - numShortBlocks; blockNum++) {
            result[offset++] = dataBytes[index];
            
            if (blockNum == 0) { stride++; }
            index += stride;
        }
    }
#endif
    
    // Add all ecc blocks, interleaved
    uint8_t blockSize = shortDataBlockLen;
    for (uint8_t blockNum = 0; blockNum < numBlocks; blockNum++) {
        
#if CZQR_LOCK_VERSION == 0 || CZQR_LOCK_VERSION >= 5
        if (blockNum == numShortBlocks) { blockSize++; }
#endif
        rs_getRemainder(blockEccLen, coeff, dataBytes, blockSize, &result[offset + blockNum], numBlocks);
        dataBytes += blockSize;
    }
    
    memcpy(data->data, result, data->capacityBytes);
    data->bitOffsetOrWidth = moduleCount;
}

// We store the Format bits tightly packed into a single byte (each of the 4 modes is 2 bits)
// The format bits can be determined by ECC_FORMAT_BITS >> (2 * ecc)
static const uint8_t ECC_FORMAT_BITS = (0x02 << 6) | (0x03 << 4) | (0x00 << 2) | (0x01 << 0);



static uint16_t qrcode_getBufferSize(uint8_t version) {
    return bb_getGridSizeBytes(4 * version + 17);
}

// @TODO: Return error if data is too big.
static int8_t qrcode_initBytes(QRCode *qrcode, uint8_t *modules, uint8_t version, uint8_t ecc, uint8_t *data, uint16_t length) {
    uint8_t size = version * 4 + 17;
    qrcode->version = version;
    qrcode->size = size;
    qrcode->ecc = ecc;
    qrcode->modules = modules;
    
    uint8_t eccFormatBits = (ECC_FORMAT_BITS >> (2 * ecc)) & 0x03;
    
#if CZQR_LOCK_VERSION == 0
    uint16_t moduleCount = NUM_RAW_DATA_MODULES[version - 1];
    uint16_t dataCapacity = moduleCount / 8 - NUM_ERROR_CORRECTION_CODEWORDS[eccFormatBits][version - 1];
#else
    version = CZQR_LOCK_VERSION;
    uint16_t moduleCount = NUM_RAW_DATA_MODULES;
    uint16_t dataCapacity = moduleCount / 8 - NUM_ERROR_CORRECTION_CODEWORDS[eccFormatBits];
#endif
    
    struct BitBucket codewords;
    uint8_t codewordBytes[bb_getBufferSizeBytes(moduleCount)];
    bb_initBuffer(&codewords, codewordBytes, (int32_t)sizeof(codewordBytes));
    
    // Place the data code words into the buffer
    int8_t mode = encodeDataCodewords(&codewords, data, length, version);
    
    if (mode < 0) { return -1; }
    qrcode->mode = mode;
    
    // Add terminator and pad up to a byte if applicable
    uint32_t padding = (dataCapacity * 8) - codewords.bitOffsetOrWidth;
    if (padding > 4) { padding = 4; }
    bb_appendBits(&codewords, 0, padding);
    bb_appendBits(&codewords, 0, (8 - codewords.bitOffsetOrWidth % 8) % 8);

    // Pad with alternate bytes until data capacity is reached
    for (uint8_t padByte = 0xEC; codewords.bitOffsetOrWidth < (dataCapacity * 8); padByte ^= 0xEC ^ 0x11) {
        bb_appendBits(&codewords, padByte, 8);
    }

    BitBucket modulesGrid;
    bb_initGrid(&modulesGrid, modules, size);
    
    BitBucket isFunctionGrid;
    uint8_t isFunctionGridBytes[bb_getGridSizeBytes(size)];
    bb_initGrid(&isFunctionGrid, isFunctionGridBytes, size);
    
    // Draw function patterns, draw all codewords, do masking
    drawFunctionPatterns(&modulesGrid, &isFunctionGrid, version, eccFormatBits);
    performErrorCorrection(version, eccFormatBits, &codewords);
    drawCodewords(&modulesGrid, &isFunctionGrid, &codewords);
    
    // Find the best (lowest penalty) mask
    uint8_t mask = 0;
    int32_t minPenalty = INT32_MAX;
    for (uint8_t i = 0; i < 8; i++) {
        drawFormatBits(&modulesGrid, &isFunctionGrid, eccFormatBits, i);
        applyMask(&modulesGrid, &isFunctionGrid, i);
        int penalty = getPenaltyScore(&modulesGrid);
        if (penalty < minPenalty) {
            mask = i;
            minPenalty = penalty;
        }
        applyMask(&modulesGrid, &isFunctionGrid, i);  // Undoes the mask due to XOR
    }
    
    qrcode->mask = mask;
    
    // Overwrite old format bits
    drawFormatBits(&modulesGrid, &isFunctionGrid, eccFormatBits, mask);
    
    // Apply the final choice of mask
    applyMask(&modulesGrid, &isFunctionGrid, mask);

    return 0;
}

static int8_t qrcode_initText(QRCode *qrcode, uint8_t *modules, uint8_t version, uint8_t ecc, const char *data) {
    return qrcode_initBytes(qrcode, modules, version, ecc, (uint8_t*)data, strlen(data));
}

static bool qrcode_getModule(QRCode *qrcode, uint8_t x, uint8_t y) {
    if (x >= qrcode->size || y >= qrcode->size) {
        return false;
    }

    uint32_t offset = y * qrcode->size + x;
    return (qrcode->modules[offset >> 3] & (1 << (7 - (offset & 0x07)))) != 0;
}

/*

*/
}  // namespace czqr
using czqr::QRCode;
using czqr::ECC_MEDIUM;
using czqr::qrcode_getBufferSize;
using czqr::qrcode_initText;
using czqr::qrcode_getModule;
// ============================================================================

// ---- TFT renk paleti (RGB565): tum ekranlar ve acilis animasyonu kullanir, setup()'tan once tanimli olmali ----
#define CZ_BLACK     0x0000
#define CZ_DARK_NAVY 0x0004
#define CZ_AMBER     0xFD20
#define CZ_ICE_BLUE  0x87FF
#define CZ_EMERALD   0x15D0   // #10B981 (web ile ayni zumrut yesil)
#define CZ_CORAL     0xFB4D   // #FF6B6B (sicaklik)
#define CZ_TEAL      0x4E78   // #4ECDC4 (nem)
#define CZ_TRACK     0x2945   // #2B2B2B (halka/izgara izi)
#define CZ_WHITE     0xFFFF
#define CZ_GRAY      0x8410
#define CZ_DARK_GRAY 0x4208
#define CZ_RED       0xF800
#define CZ_ORANGE    0xFC00

// ============================================================================
// BOLUM 3: AYARLANABILIR KONFIGURASYON
// ============================================================================

namespace Hardware {
    // ==================== PIN HARITASI (ESP32-C3 Super Mini) ====================
    // Pin degistirmek icin sadece bu bolumdeki numaralari duzenleyin.
    // GPIO8 (mavi LED) ve GPIO9 (BOOT tusu) strapping pinleridir, bilerek KULLANILMIYOR.

    // ---- SHT45 sicaklik/nem sensoru (I2C, adres 0x44) ----
    constexpr uint8_t  SDA_PIN  = 5;        // SHT45 SDA  -> GPIO5
    constexpr uint8_t  SCL_PIN  = 6;        // SHT45 SCL  -> GPIO6
    constexpr uint32_t I2C_FREQ = 100000;   // 100 kHz (standart mod)

    // ---- ST7789 240x240 IPS TFT (donanimsal SPI / FSPI, CS yok) ----
    constexpr uint8_t  TFT_SCK = 4;         // TFT "SCL" -> GPIO4 (SPI saat)
    constexpr uint8_t  TFT_SDA = 3;         // TFT "SDA" -> GPIO3 (SPI MOSI, veri)
    constexpr uint8_t  TFT_RES = 2;         // TFT "RES" -> GPIO2 (reset)
    constexpr uint8_t  TFT_DC  = 1;         // TFT "DC"  -> GPIO1 (data/command)
    constexpr uint8_t  TFT_BL  = 0;         // TFT "BLK" -> GPIO0 (arka isik, PWM)
    constexpr int8_t   TFT_CS  = -1;        // CS pini yok (modulde GND'ye bagli)
    constexpr uint8_t  SCREEN_WIDTH  = 240;
    constexpr uint8_t  SCREEN_HEIGHT = 240;

    // ---- Menu butonu ----
    // Butonun bir ucu GPIO7'ye, diger ucu GND'ye baglanir (INPUT_PULLUP, basinca LOW).
    constexpr uint8_t  BUTTON_PIN = 7;
}

namespace WiFiConfig {
    // =====================================================================================
    //  AG ADI VE SIFRELER - BURADAN DEGISTIRIN (yukledikten sonra her acilista aynen gecerli)
    //  Not: Web arayuzunden sifre degistirirseniz o kalici kaydedilir. Burada bir sifreyi
    //  degistirip yeniden yuklerseniz, kodtaki yeni deger web'deki eski degisikligin yerine gecer.
    // =====================================================================================
    constexpr const char* AP_SSID         = "CAKIR_REF";      // Wi-Fi ag adi (1-32 karakter)
    constexpr bool        AP_SSID_ADD_MAC = false;            // true: adin sonuna MAC'in son 2 baytini ekler (CAKIR_REF_A1B2)
    constexpr const char* AP_PASS         = "CakirRef2026";   // Wi-Fi sifresi (8-63 karakter)
    constexpr const char* ADMIN_USER      = "admin";          // web yonetimi ve OTA (/update) kullanici adi
    constexpr const char* ADMIN_PASS      = "cakir2026";      // yonetici (web arayuzu) sifresi (6-32 karakter)
    constexpr const char* OTA_PASS        = "cakir2026";      // OTA sifresi (6-32); "" birakirsaniz yonetici sifresi kullanilir

    // ---- Radyo ayarlari ----
    constexpr bool        CAPTIVE_PORTAL  = true;   // true: telefon baglaninca web arayuzu otomatik/oturum-ac ile acilir
    constexpr uint8_t     AP_CHANNEL      = 1;
    constexpr uint8_t     AP_MAX_CLIENTS  = 4;
    // Bazi ESP32-C3 Super Mini kartlarda anten zayifligi nedeniyle baglanti sorunu olursa
    // WIFI_POWER_8_5dBm / WIFI_POWER_11dBm deneyin. 19.5 dBm = varsayilan.
    constexpr wifi_power_t AP_TX_POWER    = WIFI_POWER_19_5dBm;

    // Hatali deger girilirse derleme sirasinda uyarir (cihazda sessizce bozuk AP acilmasin)
    static_assert(__builtin_strlen(AP_SSID) >= 1 && __builtin_strlen(AP_SSID) <= (AP_SSID_ADD_MAC ? 27 : 32), "AP_SSID 1-32 karakter olmali (MAC eklenirse en fazla 27)");
    static_assert(__builtin_strlen(AP_PASS) >= 8 && __builtin_strlen(AP_PASS) <= 63, "AP_PASS 8-63 karakter olmali");
    static_assert(__builtin_strlen(ADMIN_PASS) >= 6 && __builtin_strlen(ADMIN_PASS) <= 32, "ADMIN_PASS 6-32 karakter olmali");
    static_assert(__builtin_strlen(OTA_PASS) == 0 || (__builtin_strlen(OTA_PASS) >= 6 && __builtin_strlen(OTA_PASS) <= 32), "OTA_PASS bos veya 6-32 karakter olmali");
}

struct IntervalSettings {
    uint16_t sensorReadMs;
    uint16_t oledRefreshMs;
    uint16_t webRefreshMs;
    uint32_t historyLogMs;
    uint16_t apTimeoutSec;
    uint16_t shtReconnectSec;
    void setDefaults() {
        sensorReadMs = 1000; oledRefreshMs = 500; webRefreshMs = 2000;
        historyLogMs = 60000; apTimeoutSec = 180; shtReconnectSec = 20;
    }
};

struct CalibrationSettings {
    float tempOffset, humOffset;
    uint32_t lastCalTime;
    uint16_t validityDays;
    void setDefaults() {
        tempOffset = 0.0f; humOffset = 0.0f; lastCalTime = 0; validityDays = 90;
    }
};

struct MeasurementParams {
    uint8_t samplesPerMinute, maxHistoryMinutes, startupDurationSec, screenCycleSec;
    void setDefaults() {
        samplesPerMinute = 60; maxHistoryMinutes = 30; startupDurationSec = 3; screenCycleSec = 5;
    }
};

// ============================================================================
// BOLUM 4: GLOBAL DEGISKENLER
// ============================================================================

IntervalSettings    g_intervals;
CalibrationSettings g_calibration;
MeasurementParams   g_params;

float g_rawTemp = NAN, g_rawHum = NAN;
float g_calibratedTemp = NAN, g_calibratedHum = NAN;
bool  g_sensorConnected = false, g_isStabilized = false;

unsigned long g_lastSensorRead = 0, g_lastOledUpdate = 0, g_lastWebRefresh = 0;
unsigned long g_lastHistoryLog = 0, g_lastShtReconnect = 0, g_apStartTime = 0;
unsigned long g_lastScreenSwitch = 0;

bool g_sensorDataUpdated = false;

// v20: AP_MODE = kalici AP calisiyor; AP_TIMEOUT = AP baslatilamadi (periyodik yeniden denenir)
enum class SystemState { STARTUP, AP_MODE, AP_TIMEOUT, WIFI_CONNECTED };
SystemState g_currentState = SystemState::STARTUP;

// Ekran yonetimi
enum class ScreenID { SPLASH, MAIN_DIGITAL, DUAL_GAUGE, GRAPH, STATUS, AP_INFO, URL_INFO };
ScreenID g_currentScreen = ScreenID::SPLASH;
ScreenID g_lastScreen = ScreenID::SPLASH;
uint8_t  g_screenIndex = 0;

// Hangi ekranlarin normal donguye girecegini belirleyen bitmask (web arayuzunden secilebilir)
// bit0=MAIN_DIGITAL, bit1=DUAL_GAUGE, bit2=GRAPH, bit3=STATUS
constexpr uint8_t SCREEN_MASK_MAIN   = 0x01;
constexpr uint8_t SCREEN_MASK_GAUGE  = 0x02;
constexpr uint8_t SCREEN_MASK_GRAPH  = 0x04;
constexpr uint8_t SCREEN_MASK_STATUS = 0x08;
constexpr uint8_t SCREEN_MASK_ALL    = 0x0F;
uint8_t g_screenEnabledMask = SCREEN_MASK_ALL;
uint8_t g_brightness = 100;            // ekran parlakligi (%10-%100), web'den ayarlanir
int     g_rssi = 0;                    // WiFi sinyal gucu (dBm) - 2,5 sn'de bir guncellenir
unsigned long g_lastRssiMs = 0;
bool    g_rssiLinkUp = false;

// Saat dilimi (Turkiye UTC+3). NTP istemcisi UTC calisir; yerel saat sadece ekranda hesaplanir.
constexpr uint32_t TZ_OFFSET_S = 10800;

// WiFi olaylari ve ertelenmis yeniden baslatma (olay task'inda bloklayan is yapilmaz)
volatile bool g_restartPending = false;
bool g_webStarted = false;   // web sunucu AP ayaga kalkinca bir kez baslatilir
unsigned long g_restartAtMs = 0;
String g_adminPass;          // yonetici sifresi: kod sabiti veya web'den degistirilmis (NVS) deger
String g_apPass;             // AP (Wi-Fi) sifresi: kod sabiti veya web'den degistirilmis (NVS) deger
String g_otaPass;            // OTA sifresi; bos ise yonetici sifresi kullanilir
String g_apSsid;             // Wi-Fi ag adi (WiFiConfig::AP_SSID [+ MAC])
uint32_t      g_timeNonce   = 0;   // /api/time icin tek kullanimlik jeton (CSRF korumasi)
unsigned long g_timeNonceMs = 0;
uint32_t g_historySeq = 0;   // her yeni gecmis kaydinda artar (grafik sadece o zaman yeniden cizilir)

// AP/QR ekraninin dongudeki bekleme suresi (QR taranabilsin diye normal ekranlardan uzun)
constexpr unsigned long AP_INFO_CYCLE_MS = 9000UL;

// Fiziksel buton (opsiyonel donanim eklentisi) durumu
bool g_autoCyclePaused = false;
bool g_buttonLastReading = HIGH;
bool g_buttonStableState = HIGH;
unsigned long g_buttonLastDebounceTime = 0;
unsigned long g_buttonPressStartTime = 0;
bool g_buttonLongPressHandled = false;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 30;
constexpr unsigned long BUTTON_LONGPRESS_MS = 1000;

// ============================================================================
// BOLUM 5: VERI YAPILARI (STATIK - HEAP GUVENLIGI)
// ============================================================================

struct HistoryRecord {
    uint32_t timestamp;
    float temperature, humidity;
    uint8_t sampleCount;
    float tempStdDev, humStdDev;
    uint8_t qualityFlag;
};

struct HistStats {
    bool  valid;
    float tMin, tMax, tAvg;
    float hMin, hMax, hAvg;
};

struct MinuteBuffer {
    float tempSamples[60];
    float humSamples[60];
    uint8_t sampleCount = 0;
    uint32_t startTime = 0;
    void clear() { sampleCount = 0; startTime = 0; }
    bool isFull() const { return sampleCount >= g_params.samplesPerMinute; }
    // Bir kayit icin beklenen ornek sayisinin yarisi (1..30); sensor/kayit araligina gore uyarlanir
    uint8_t requiredSamples() const {
        uint32_t expected = g_intervals.historyLogMs / (g_intervals.sensorReadMs ? g_intervals.sensorReadMs : 1);
        uint32_t need = expected / 2;
        if (need < 1) need = 1;
        if (need > 30) need = 30;
        return (uint8_t)need;
    }
    bool hasEnoughSamples() const { return sampleCount >= requiredSamples(); }
    void push(float t, float h) {
        if (sampleCount >= 60) {   // doluysa en eski ornegi at: ortalama hep son 60 ornegi kapsar
            memmove(tempSamples, tempSamples + 1, 59 * sizeof(float));
            memmove(humSamples,  humSamples + 1,  59 * sizeof(float));
            sampleCount = 59;
        }
        tempSamples[sampleCount] = t;
        humSamples[sampleCount]  = h;
        sampleCount++;
    }
};

constexpr size_t MAX_HISTORY = 30;

// ============================================================================
// BOLUM 6: GLOBAL NESNELER
// ============================================================================

TwoWire I2C_Wire = TwoWire(0);
// ESP32-C3 icin FSPI (HSPI sembolu C3'te tanimli degildir)
SPIClass SPI2(FSPI);
Adafruit_ST7789 g_display = Adafruit_ST7789(&SPI2, Hardware::TFT_CS, Hardware::TFT_DC, Hardware::TFT_RES);
Adafruit_SHT4x   g_sht45;
WebServer        g_server(80);
DNSServer        g_dns;                 // captive portal: tum alan adlari 192.168.4.1'e cozulur
bool             g_dnsStarted = false;
HTTPUpdateServer g_httpUpdater;
// --- Saat: internet yok; telefon saati /api/time ile gelir ---
constexpr uint32_t TIME_VALID_MIN = 1700000000UL;   // Kasim 2023 sonrasi
constexpr uint32_t TIME_VALID_MAX = 4102444800UL;   // 2100 oncesi
bool g_timeSynced  = false;
constexpr uint32_t WDT_TIMEOUT_S = 30;            // OTA yuklemesi tek handleClient() icinde bittigi icin 30 sn'den kisa yapmayin
Preferences      g_prefs;

HistoryRecord g_historyBuffer[MAX_HISTORY];
size_t g_historyIndex = 0;
size_t g_historyCount = 0;
MinuteBuffer g_minuteBuffer;

// --- Yardimci fonksiyonlar (tum tipler yukarida tanimli) ---
long  clampL(long v, long lo, long hi)    { return v < lo ? lo : (v > hi ? hi : v); }
float clampF(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// i=0 -> en eski kayit, i=count-1 -> en yeni kayit (ring buffer sirasi duzeltilmis)
const HistoryRecord& histAt(size_t i) {
    size_t start = (g_historyIndex + MAX_HISTORY - g_historyCount) % MAX_HISTORY;
    return g_historyBuffer[(start + i) % MAX_HISTORY];
}

HistStats getHistStats() {
    HistStats st = {false, 0, 0, 0, 0, 0, 0};
    if (g_historyCount == 0) return st;
    st.tMin = st.hMin = 1e9f;
    st.tMax = st.hMax = -1e9f;
    float sumT = 0, sumH = 0;
    for (size_t i = 0; i < g_historyCount; i++) {
        const HistoryRecord& r = histAt(i);
        if (r.temperature < st.tMin) st.tMin = r.temperature;
        if (r.temperature > st.tMax) st.tMax = r.temperature;
        if (r.humidity < st.hMin) st.hMin = r.humidity;
        if (r.humidity > st.hMax) st.hMax = r.humidity;
        sumT += r.temperature;
        sumH += r.humidity;
    }
    st.tAvg = sumT / g_historyCount;
    st.hAvg = sumH / g_historyCount;
    st.valid = true;
    return st;
}

// ============================================================================
// BOLUM 7: WEB ARAYUZU (ONCEKI CALISAN HALI - DEGISIM YOK)
// ============================================================================

const char WEB_PAGE_PART1[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ÇAKIR REFERANS CIHAZI premium_wifi7</title>
    <!-- v20: tamamen internetsiz; harici script/font/CSS yok -->
    <style>
        :root {
            --primary-bg: #0a0e27;
            --secondary-bg: rgba(16, 20, 40, 0.7);
            --glass-bg: rgba(255, 255, 255, 0.05);
            --glass-border: rgba(255, 255, 255, 0.1);
            --accent-heat: #ff6b6b;
            --accent-humidity: #4ecdc4;
            --accent-purple: #a855f7;
            --text-primary: #ffffff;
            --text-secondary: rgba(255, 255, 255, 0.7);
            --text-muted: rgba(255, 255, 255, 0.5);
        }
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: system-ui, -apple-system, 'Segoe UI', Roboto, 'Helvetica Neue', Arial, sans-serif;
            background: var(--primary-bg);
            color: var(--text-primary);
            min-height: 100vh;
            position: relative;
        }
        .bg-animation {
            position: fixed; top: 0; left: 0; width: 100%; height: 100%;
            z-index: -1;
            background:
                radial-gradient(circle at 20% 50%, rgba(120, 119, 198, 0.3) 0%, transparent 50%),
                radial-gradient(circle at 80% 80%, rgba(255, 107, 107, 0.2) 0%, transparent 50%),
                radial-gradient(circle at 40% 20%, rgba(78, 205, 196, 0.2) 0%, transparent 50%);
            animation: bgMove 20s ease-in-out infinite;
        }
        @keyframes bgMove {
            0%, 100% { transform: translate(0, 0) scale(1); }
            33% { transform: translate(30px, -30px) scale(1.1); }
            66% { transform: translate(-20px, 20px) scale(0.9); }
        }
        .shape {
            position: fixed; border-radius: 50%; filter: blur(80px); opacity: 0.5; z-index: -1;
            animation: float 10s ease-in-out infinite;
        }
        .shape-1 {
            width: 400px; height: 400px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            top: -100px; right: -100px; animation-delay: 0s;
        }
        .shape-2 {
            width: 300px; height: 300px;
            background: linear-gradient(135deg, #f093fb 0%, #f5576c 100%);
            bottom: -50px; left: -50px; animation-delay: -5s;
        }
        @keyframes float {
            0%, 100% { transform: translate(0, 0) rotate(0deg); }
            50% { transform: translate(30px, 30px) rotate(180deg); }
        }
        header {
            padding: 20px 40px; display: flex; justify-content: space-between; align-items: center;
            backdrop-filter: blur(20px); background: var(--glass-bg);
            border-bottom: 1px solid var(--glass-border);
            position: sticky; top: 0; z-index: 100;
        }
        .logo { display: flex; align-items: center; gap: 15px; }
        .logo-icon {
            width: 50px; height: 50px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            border-radius: 15px; display: flex; align-items: center; justify-content: center;
            font-size: 24px; box-shadow: 0 10px 30px rgba(102, 126, 234, 0.4);
            animation: pulse 2s ease-in-out infinite;
        }
        @keyframes pulse {
            0%, 100% { transform: scale(1); box-shadow: 0 10px 30px rgba(102, 126, 234, 0.4); }
            50% { transform: scale(1.05); box-shadow: 0 15px 40px rgba(102, 126, 234, 0.6); }
        }
        .logo-text h1 {
            font-size: 1.5rem; font-weight: 700;
            background: linear-gradient(135deg, #fff 0%, #a5b4fc 100%);
            -webkit-background-clip: text; -webkit-text-fill-color: transparent;
        }
        .logo-text span { font-size: 0.8rem; color: var(--text-muted); font-weight: 500; }
        .header-actions { display: flex; gap: 15px; align-items: center; }
        .live-clock {
            font-family: 'Courier New', monospace; font-size: 1.2rem; font-weight: 600;
            color: var(--accent-purple); text-shadow: 0 0 20px rgba(168, 85, 247, 0.5);
        }
        .btn-icon {
            width: 45px; height: 45px; border-radius: 12px;
            border: 1px solid var(--glass-border); background: var(--glass-bg);
            color: var(--text-primary); cursor: pointer; display: flex;
            align-items: center; justify-content: center; font-size: 1.2rem;
            transition: all 0.3s ease; backdrop-filter: blur(10px);
        }
        .btn-icon:hover {
            background: rgba(255, 255, 255, 0.1); transform: translateY(-2px);
            box-shadow: 0 10px 30px rgba(0, 0, 0, 0.3);
        }
        .container { max-width: 1400px; margin: 0 auto; padding: 40px 20px; }
        .hero {
            text-align: center; margin-bottom: 50px; padding: 40px;
            background: var(--glass-bg); border-radius: 30px;
            border: 1px solid var(--glass-border); backdrop-filter: blur(20px);
            box-shadow: 0 0 40px rgba(168, 85, 247, 0.3);
        }
        .hero h2 {
            font-size: 3rem; font-weight: 800; margin-bottom: 10px;
            background: linear-gradient(135deg, #fff 0%, #a5b4fc 50%, #c084fc 100%);
            -webkit-background-clip: text; -webkit-text-fill-color: transparent;
        }
        .hero p { font-size: 1.2rem; color: var(--text-secondary); max-width: 600px; margin: 0 auto; }
        .sensors-grid {
            display: grid; grid-template-columns: repeat(auto-fit, minmax(350px, 1fr));
            gap: 30px; margin-bottom: 40px;
        }
        .sensor-card {
            background: var(--glass-bg); border: 1px solid var(--glass-border);
            border-radius: 30px; padding: 40px; position: relative; overflow: hidden;
            backdrop-filter: blur(20px); transition: all 0.4s ease;
        }
        .sensor-card:hover {
            transform: translateY(-10px); box-shadow: 0 30px 60px rgba(0, 0, 0, 0.4);
            border-color: rgba(255, 255, 255, 0.2);
        }
        .sensor-header {
            display: flex; justify-content: space-between; align-items: center;
            margin-bottom: 30px;
        }
        .sensor-title { display: flex; align-items: center; gap: 15px; }
        .sensor-icon {
            width: 60px; height: 60px; border-radius: 20px;
            display: flex; align-items: center; justify-content: center;
            font-size: 28px; position: relative;
        }
        .temp-card .sensor-icon {
            background: linear-gradient(135deg, rgba(255, 107, 107, 0.2) 0%, rgba(255, 107, 107, 0.05) 100%);
            border: 1px solid rgba(255, 107, 107, 0.3);
        }
        .humidity-card .sensor-icon {
            background: linear-gradient(135deg, rgba(78, 205, 196, 0.2) 0%, rgba(78, 205, 196, 0.05) 100%);
            border: 1px solid rgba(78, 205, 196, 0.3);
        }
        .sensor-label h3 {
            font-size: 0.9rem; text-transform: uppercase; letter-spacing: 3px;
            color: var(--text-muted); margin-bottom: 5px;
        }
        .sensor-status { display: flex; align-items: center; gap: 8px; font-size: 0.85rem; color: #10b981; }
        .status-dot {
            width: 8px; height: 8px; background: #10b981;
            border-radius: 50%; box-shadow: 0 0 10px #10b981;
            animation: blink 2s infinite;
        }
        @keyframes blink { 0%, 100% { opacity: 1; } 50% { opacity: 0.5; } }
        .gauge-3d {
            width: 250px; height: 250px; margin: 0 auto 30px;
            position: relative; perspective: 1000px;
        }
        .gauge-svg { width: 100%; height: 100%; transform: rotate(-90deg); }
        .gauge-bg { fill: none; stroke: rgba(255, 255, 255, 0.1); stroke-width: 15; }
        .gauge-progress {
            fill: none; stroke-width: 15; stroke-linecap: round;
            transition: stroke-dashoffset 1s ease;
            filter: drop-shadow(0 0 10px currentColor);
        }
        .temp-card .gauge-progress { stroke: var(--accent-heat); }
        .humidity-card .gauge-progress { stroke: var(--accent-humidity); }
        .gauge-center {
            position: absolute; top: 50%; left: 50%;
            transform: translate(-50%, -50%); text-align: center;
        }
        .gauge-value { font-size: 4rem; font-weight: 800; line-height: 1; }
        .temp-card .gauge-value { color: var(--accent-heat); }
        .humidity-card .gauge-value { color: var(--accent-humidity); }
        .gauge-unit { font-size: 1.5rem; color: var(--text-muted); font-weight: 300; }
        .stats-row { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }
        .stat-box {
            background: rgba(255, 255, 255, 0.03); border-radius: 15px;
            padding: 15px; text-align: center; border: 1px solid rgba(255, 255, 255, 0.05);
        }
        .stat-label {
            font-size: 0.75rem; text-transform: uppercase; letter-spacing: 2px;
            color: var(--text-muted); margin-bottom: 5px;
        }
        .stat-value { font-size: 1.3rem; font-weight: 700; }
        .chart-section {
            background: var(--glass-bg); border: 1px solid var(--glass-border);
            border-radius: 30px; padding: 40px; margin-bottom: 40px;
            backdrop-filter: blur(20px);
        }
        .chart-header {
            display: flex; justify-content: space-between; align-items: center;
            margin-bottom: 30px; flex-wrap: wrap; gap: 20px;
        }
        .chart-title { display: flex; align-items: center; gap: 15px; }
        .chart-title h3 { font-size: 1.5rem; font-weight: 700; }
        .chart-title span {
            font-size: 0.85rem; color: var(--text-muted);
            background: rgba(168, 85, 247, 0.2); padding: 5px 15px;
            border-radius: 20px; border: 1px solid rgba(168, 85, 247, 0.3);
        }
        .time-selector {
            display: flex; gap: 10px; background: rgba(255, 255, 255, 0.05);
            padding: 5px; border-radius: 15px;
        }
        .time-btn {
            padding: 10px 20px; border: none; background: transparent;
            color: var(--text-secondary); border-radius: 10px; cursor: pointer;
            font-weight: 600; transition: all 0.3s ease; font-size: 0.9rem;
        }
        .time-btn:hover { color: var(--text-primary); background: rgba(255, 255, 255, 0.1); }
        .time-btn.active {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white; box-shadow: 0 5px 20px rgba(102, 126, 234, 0.4);
        }
        .chart-container { position: relative; height: 400px; }
        .export-section {
            display: flex; gap: 15px; justify-content: center; flex-wrap: wrap; margin-bottom: 40px;
        }
        .btn-export {
            padding: 15px 30px; border: none; border-radius: 15px; cursor: pointer;
            font-weight: 600; font-size: 1rem; display: flex; align-items: center;
            gap: 10px; transition: all 0.3s ease; position: relative; overflow: hidden;
        }
        .btn-export::before {
            content: ''; position: absolute; top: 0; left: -100%;
            width: 100%; height: 100%;
            background: linear-gradient(90deg, transparent, rgba(255,255,255,0.2), transparent);
            transition: left 0.5s ease;
        }
        .btn-export:hover::before { left: 100%; }
        .btn-pdf {
            background: linear-gradient(135deg, #ff6b6b 0%, #ee5a24 100%);
            color: white; box-shadow: 0 10px 30px rgba(255, 107, 107, 0.3);
        }
        .btn-csv {
            background: linear-gradient(135deg, #4ecdc4 0%, #44a3aa 100%);
            color: white; box-shadow: 0 10px 30px rgba(78, 205, 196, 0.3);
        }
        .btn-export:hover { transform: translateY(-3px); box-shadow: 0 15px 40px rgba(0, 0, 0, 0.4); }
        .modal-overlay {
            position: fixed; inset: 0; background: rgba(0, 0, 0, 0.8);
            backdrop-filter: blur(10px); z-index: 1000; display: none;
            align-items: center; justify-content: center; opacity: 0;
            transition: opacity 0.3s ease;
        }
        .modal-overlay.active { display: flex; opacity: 1; }
        .modal {
            background: var(--secondary-bg); border: 1px solid var(--glass-border);
            border-radius: 30px; width: 90%; max-width: 600px; max-height: 90vh;
            overflow-y: auto; transform: scale(0.9); transition: transform 0.3s ease;
            box-shadow: 0 50px 100px rgba(0, 0, 0, 0.5);
        }
        .modal-overlay.active .modal { transform: scale(1); }
        .modal-header {
            padding: 30px; border-bottom: 1px solid var(--glass-border);
            display: flex; justify-content: space-between; align-items: center;
        }
        .modal-header h2 { font-size: 1.5rem; display: flex; align-items: center; gap: 10px; }
        .btn-close {
            width: 40px; height: 40px; border-radius: 50%;
            border: 1px solid var(--glass-border); background: transparent;
            color: var(--text-secondary); cursor: pointer; font-size: 1.5rem;
            transition: all 0.3s ease;
        }
        .btn-close:hover { background: rgba(255, 107, 107, 0.2); color: var(--accent-heat); transform: rotate(90deg); }
        .modal-body { padding: 30px; }
        .settings-group { margin-bottom: 30px; }
        .settings-group h4 {
            font-size: 0.9rem; text-transform: uppercase; letter-spacing: 2px;
            color: var(--accent-purple); margin-bottom: 20px;
            display: flex; align-items: center; gap: 10px;
        }
        .setting-item {
            background: rgba(255, 255, 255, 0.03); border: 1px solid rgba(255, 255, 255, 0.05);
            border-radius: 15px; padding: 20px; margin-bottom: 15px;
            display: flex; justify-content: space-between; align-items: center;
            transition: all 0.3s ease;
        }
        .setting-item:hover { background: rgba(255, 255, 255, 0.05); border-color: rgba(255, 255, 255, 0.1); }
        .setting-info h5 { font-size: 1rem; margin-bottom: 5px; }
        .setting-info p { font-size: 0.85rem; color: var(--text-muted); }
        .setting-control { display: flex; align-items: center; gap: 15px; }
        .input-number {
            width: 100px; padding: 10px 15px;
            border: 1px solid var(--glass-border); background: rgba(0, 0, 0, 0.3);
            color: var(--text-primary); border-radius: 10px;
            font-size: 1rem; text-align: center; font-weight: 600;
        }
        .input-number:focus { outline: none; border-color: var(--accent-purple); box-shadow: 0 0 0 3px rgba(168, 85, 247, 0.2); }
        .input-text {
            width: 100%; padding: 12px 15px;
            border: 1px solid var(--glass-border); background: rgba(0, 0, 0, 0.3);
            color: var(--text-primary); border-radius: 12px;
            font-size: 1rem; font-weight: 500;
        }
        .input-text:focus { outline: none; border-color: var(--accent-purple); box-shadow: 0 0 0 3px rgba(168, 85, 247, 0.2); }
        .unit-label { color: var(--text-muted); font-size: 0.9rem; }
        .btn-save {
            width: 100%; padding: 18px; border: none; border-radius: 15px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white; font-size: 1.1rem; font-weight: 700; cursor: pointer;
            transition: all 0.3s ease; text-transform: uppercase; letter-spacing: 2px;
        }
        .btn-save:hover { transform: translateY(-2px); box-shadow: 0 15px 40px rgba(102, 126, 234, 0.4); }
        footer {
            background: var(--glass-bg); border-top: 1px solid var(--glass-border);
            backdrop-filter: blur(20px); padding: 60px 40px 30px; margin-top: 60px;
        }
        .footer-content {
            max-width: 1400px; margin: 0 auto;
            display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 40px;
        }
        .footer-brand h3 {
            font-size: 1.5rem; margin-bottom: 15px;
            background: linear-gradient(135deg, #fff 0%, #a5b4fc 100%);
            -webkit-background-clip: text; -webkit-text-fill-color: transparent;
        }
        .footer-brand p { color: var(--text-secondary); line-height: 1.8; }
        .footer-contact h4 { font-size: 1.1rem; margin-bottom: 20px; color: var(--accent-purple); }
        .contact-item {
            display: flex; align-items: center; gap: 15px; margin-bottom: 15px;
            color: var(--text-secondary); transition: all 0.3s ease;
        }
        .contact-item:hover { color: var(--text-primary); transform: translateX(5px); }
        .contact-icon {
            width: 40px; height: 40px; background: rgba(168, 85, 247, 0.1);
            border-radius: 10px; display: flex; align-items: center; justify-content: center;
            font-size: 1.2rem;
        }
        .footer-bottom {
            max-width: 1400px; margin: 40px auto 0; padding-top: 30px;
            border-top: 1px solid var(--glass-border); text-align: center;
            color: var(--text-muted); font-size: 0.9rem;
        }
        .footer-bottom strong { color: var(--text-primary); }
        .loading-overlay {
            position: fixed; inset: 0; background: var(--primary-bg);
            z-index: 9999; display: flex; flex-direction: column;
            align-items: center; justify-content: center;
            transition: opacity 0.5s ease;
        }
        .loading-overlay.hidden { opacity: 0; pointer-events: none; }
        .loader {
            width: 80px; height: 80px;
            border: 4px solid rgba(255, 255, 255, 0.1);
            border-top-color: var(--accent-purple); border-radius: 50%;
            animation: spin 1s linear infinite;
        }
        @keyframes spin { to { transform: rotate(360deg); } }
        .loading-text { margin-top: 20px; font-size: 1.2rem; color: var(--text-secondary); letter-spacing: 3px; }
        @media (max-width: 768px) {
            .hero h2 { font-size: 2rem; }
            .sensors-grid { grid-template-columns: 1fr; }
            .gauge-3d { width: 200px; height: 200px; }
            .gauge-value { font-size: 3rem; }
            header { padding: 15px 20px; }
            .container { padding: 20px 15px; }
        }
        ::-webkit-scrollbar { width: 10px; }
        ::-webkit-scrollbar-track { background: var(--primary-bg); }
        ::-webkit-scrollbar-thumb { background: var(--glass-border); border-radius: 5px; }
        ::-webkit-scrollbar-thumb:hover { background: var(--accent-purple); }
        .report-form { display: grid; gap: 20px; }
        .form-row { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }
        .form-group { display: flex; flex-direction: column; gap: 8px; }
        .form-group label { font-size: 0.9rem; color: var(--text-secondary); font-weight: 500; }
        .form-group input {
            padding: 12px 15px; border: 1px solid var(--glass-border);
            background: rgba(0, 0, 0, 0.3); color: var(--text-primary);
            border-radius: 12px; font-size: 1rem; transition: all 0.3s ease;
        }
        .form-group input:focus { outline: none; border-color: var(--accent-purple); box-shadow: 0 0 0 3px rgba(168, 85, 247, 0.2); }
        .report-modal { max-width: 700px; }
        @media (max-width: 600px) { .form-row { grid-template-columns: 1fr; } }
        @media print {
            @page { size: A4 portrait; margin: 12mm 10mm 10mm 10mm; }
            body, html {
                width: 190mm; margin: 0 !important; padding: 0 !important;
                background: white !important; color: #000 !important; font-size: 9pt; line-height: 1.35;
                font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            }
            .no-print { display: none !important; }
            #printableArea { display: block !important; width: 100%; padding: 0; margin: 0; }
            .print-header {
                text-align: center; margin-bottom: 10px; border-bottom: 2px solid #000; padding-bottom: 6px;
            }
            .print-title { font-size: 16pt; font-weight: 800; color: #000; margin-bottom: 2px; letter-spacing: 1px; }
            .print-subtitle { font-size: 11pt; font-weight: 600; color: #1a1a1a; margin-bottom: 4px; }
            .print-doc-info { font-size: 7.5pt; color: #333; margin-top: 2px; }

            /* --- BILGI KUTUSU: flex yerine grid (yazdirma sayfalamasiyla daha uyumlu, ust uste binme olmaz) --- */
            .print-info-box {
                position: relative; border: 1px solid #333; padding: 8px 10px 8px 10px;
                margin-bottom: 10px; background: #f7f7f7; border-radius: 4px;
            }
            .print-info-grid { display: grid; grid-template-columns: 110px 1fr; row-gap: 3px; column-gap: 6px; max-width: 76%; }
            .print-label { font-weight: 700; color: #000; font-size: 8.5pt; }
            .print-value { color: #000; font-weight: 500; font-size: 8.5pt; word-break: break-word; }

            /* --- RAPOR QR KODU: bilgi kutusunun sag ustunde, iletisim vCard'i tasir --- */
            .print-qr-box {
                position: absolute; top: 8px; right: 10px; width: 68px; text-align: center;
            }
            .print-qr-box canvas { width: 60px; height: 60px; }
            .print-qr-caption { font-size: 6pt; color: #333; margin-top: 2px; line-height: 1.1; }

            .print-section { margin-bottom: 10px; }
            .print-section.avoid-break { page-break-inside: avoid; }
            .print-section h3 {
                font-size: 10pt; color: #000; border-bottom: 1px solid #999;
                padding-bottom: 3px; margin-bottom: 5px; font-weight: 700;
            }

            /* --- NOTLAR KUTUSU: gercek bir kutu gorunumu, uzun metin duzgun sarilir --- */
            .print-notes-box {
                border: 1px solid #999; border-radius: 4px; background: #fafafa;
                padding: 8px 10px; font-size: 8.5pt; color: #000;
                white-space: pre-wrap; word-break: break-word; min-height: 14px;
            }

            .print-table {
                width: 100%; border-collapse: collapse; margin: 4px 0; font-size: 8pt;
            }
            .print-table th, .print-table td {
                border: 1px solid #555; padding: 3px 4px; text-align: center;
            }
            .print-table th { background-color: #e8e8e8; font-weight: 700; color: #000; font-size: 7.5pt; }
            .print-table td { color: #000; }
            .print-table tr:nth-child(even) { background-color: #f5f5f5; }
            .print-stats-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; margin-bottom: 8px; }
            .print-stat-box { border: 1px solid #999; padding: 6px 8px; border-radius: 4px; background: #f7f7f7; }
            .print-stat-title { font-size: 7.5pt; color: #333; text-transform: uppercase; letter-spacing: 0.5px; margin-bottom: 2px; }
            .print-stat-value { font-size: 11pt; font-weight: 700; color: #000; }
            .print-footer {
                margin-top: 10px; text-align: center; font-size: 7pt;
                border-top: 1px solid #999; padding-top: 5px; color: #333;
            }
            .print-footer p { margin: 1px 0; }
            .print-page-number { font-size: 7pt; color: #333; text-align: right; margin-top: 4px; }

            /* --- IMZA + KASE ALANI: 3 sutun (teknisyen imza / kase / musteri imza) --- */
            .print-signature-area { margin-top: 15px; display: grid; grid-template-columns: 1fr 0.7fr 1fr; gap: 20px; page-break-inside: avoid; }
            .print-sig-box { border-top: 1px solid #555; padding-top: 4px; margin-top: 25px; }
            .print-sig-label { font-size: 7.5pt; color: #333; }
            .print-stamp-box {
                border: 1px dashed #666; border-radius: 4px; height: 60px;
                display: flex; align-items: center; justify-content: center;
                font-size: 7.5pt; color: #666;
            }
        }
    </style>
</head>
<body>
    <div class="loading-overlay" id="loadingScreen">
        <div class="loader"></div>
        <div class="loading-text">SISTEM BASLATILIYOR...</div>
    </div>
    <div class="bg-animation"></div>
    <div class="shape shape-1"></div>
    <div class="shape shape-2"></div>
    <header>
        <div class="logo">
            <div class="logo-icon">🌡️</div>
            <div class="logo-text">
                <h1>SHT45 Pro Elite</h1>
                <span>Profesyonel Sensör Sistemi</span>
            </div>
        </div>
        <div class="header-actions">
            <div class="live-clock" id="liveClock">00:00:00</div>
            <button class="btn-icon" onclick="openSettings()" title="Ayarlar">⚙️</button>
            <button class="btn-icon" onclick="location.reload()" title="Yenile">🔄</button>
        </div>
    </header>
    <div class="container no-print">
        <div class="hero">
            <h2>Gerçek Zamanlı İzleme</h2>
            <p>Endüstriyel hassasiyette sıcaklık ve nem takibi. Kalibre edilebilir sensör teknolojisi ile maksimum doğruluk.</p>
        </div>
        <div class="sensors-grid">
            <div class="sensor-card temp-card">
                <div class="sensor-header">
                    <div class="sensor-title">
                        <div class="sensor-icon">🔥</div>
                        <div>
                            <h3>Sıcaklık</h3>
                            <div class="sensor-status">
                                <div class="status-dot"></div>
                                <span>Canlı</span>
                            </div>
                        </div>
                    </div>
                </div>
                <div class="gauge-3d">
                    <svg class="gauge-svg" viewBox="0 0 200 200">
                        <circle class="gauge-bg" cx="100" cy="100" r="85"/>
                        <circle class="gauge-progress" id="tempGauge" cx="100" cy="100" r="85"
                                stroke-dasharray="534" stroke-dashoffset="534"/>
                    </svg>
                    <div class="gauge-center">
                        <div class="gauge-value" id="tempValue">--.-</div>
                        <div class="gauge-unit">°C</div>
                    </div>
                </div>
                <div class="stats-row">
                    <div class="stat-box">
                        <div class="stat-label">Minimum</div>
                        <div class="stat-value" id="tempMin" style="color: var(--accent-heat);">--.-°C</div>
                    </div>
                    <div class="stat-box">
                        <div class="stat-label">Maksimum</div>
                        <div class="stat-value" id="tempMax" style="color: var(--accent-heat);">--.-°C</div>
                    </div>
                </div>
            </div>
            <div class="sensor-card humidity-card">
                <div class="sensor-header">
                    <div class="sensor-title">
                        <div class="sensor-icon">💧</div>
                        <div>
                            <h3>Nem</h3>
                            <div class="sensor-status">
                                <div class="status-dot"></div>
                                <span>Canlı</span>
                            </div>
                        </div>
                    </div>
                </div>
                <div class="gauge-3d">
                    <svg class="gauge-svg" viewBox="0 0 200 200">
                        <circle class="gauge-bg" cx="100" cy="100" r="85"/>
                        <circle class="gauge-progress" id="humidityGauge" cx="100" cy="100" r="85"
                                stroke-dasharray="534" stroke-dashoffset="534"/>
                    </svg>
                    <div class="gauge-center">
                        <div class="gauge-value" id="humidityValue">--.-</div>
                        <div class="gauge-unit">%</div>
                    </div>
                </div>
                <div class="stats-row">
                    <div class="stat-box">
                        <div class="stat-label">Minimum</div>
                        <div class="stat-value" id="humidityMin" style="color: var(--accent-humidity);">--.-%</div>
                    </div>
                    <div class="stat-box">
                        <div class="stat-label">Maksimum</div>
                        <div class="stat-value" id="humidityMax" style="color: var(--accent-humidity);">--.-%</div>
                    </div>
                </div>
            </div>
        </div>
        <div class="chart-section">
            <div class="chart-header">
                <div class="chart-title">
                    <h3>📊 Veri Analizi</h3>
                    <span id="dataCount">0 veri noktası</span>
                </div>
                <div class="time-selector">
                    <button class="time-btn active" onclick="setTimeRange(10, this)">10 DK</button>
                    <button class="time-btn" onclick="setTimeRange(20, this)">20 DK</button>
                    <button class="time-btn" onclick="setTimeRange(30, this)">30 DK</button>
                </div>
            </div>
            <div class="chart-container">
                <canvas id="sensorChart" style="display:block;touch-action:pan-y;"></canvas>
            </div>
        </div>
        <div class="export-section">
            <button class="btn-export btn-pdf" onclick="openReportModal()">
                <span>📄</span><span>PDF Rapor Oluştur</span>
            </button>
            <button class="btn-export btn-csv" onclick="exportCSV()">
                <span>📊</span><span>CSV Verisi İndir</span>
            </button>
        </div>
    </div>

    <!-- RAPOR BİLGİ GİRİŞ MODAL -->
    <div class="modal-overlay" id="reportModal">
        <div class="modal report-modal">
            <div class="modal-header">
                <h2>📄 Rapor Bilgileri</h2>
                <button class="btn-close" onclick="closeReportModal()">×</button>
            </div>
            <div class="modal-body">
                <div class="report-form">
                    <div class="form-row">
                        <div class="form-group">
                            <label for="reportNo">Rapor No</label>
                            <input type="text" class="input-text" id="reportNo" placeholder="CR-2026-001">
                        </div>
                        <div class="form-group">
                            <label for="reportDate">Tarih / Saat</label>
                            <input type="text" class="input-text" id="reportDate" readonly>
                        </div>
                    </div>
                    <div class="form-group">
                        <label for="customerName">Müşteri Adı Soyadı / Firma</label>
                        <input type="text" class="input-text" id="customerName" placeholder="Müşteri adı veya firma unvanı">
                    </div>
                    <div class="form-row">
                        <div class="form-group">
                            <label for="deviceName">Cihaz / Cihaz Tipi</label>
                            <input type="text" class="input-text" id="deviceName" value="SHT45 Pro Elite">
                        </div>
                        <div class="form-group">
                            <label for="deviceSerial">Seri No / Cihaz No</label>
                            <input type="text" class="input-text" id="deviceSerial" placeholder="Cihaz seri numarası">
                        </div>
                    </div>
                    <div class="form-group">
                        <label for="measurementLocation">Ölçüm Yeri / Lokasyon</label>
                        <input type="text" class="input-text" id="measurementLocation" placeholder="Ölçüm yapılan yer">
                    </div>
                    <div class="form-group">
                        <label for="technicianName">Teknisyen / Sorumlu</label>
                        <input type="text" class="input-text" id="technicianName" value="Mehmet Çakır">
                    </div>
                    <div class="form-group">
                        <label for="notes">Notlar / Açıklamalar</label>
                        <input type="text" class="input-text" id="notes" placeholder="Ek notlar...">
                    </div>
                    <button class="btn-save" onclick="generatePrintableReport()">
                        🖨️ Raporu Yazdır / PDF Olarak Kaydet
                    </button>
                </div>
            </div>
        </div>
    </div>

    <div class="modal-overlay" id="settingsModal">
        <div class="modal">
            <div class="modal-header">
                <h2>⚙️ Cihaz Ayarları</h2>
                <button class="btn-close" onclick="closeSettings()">×</button>
            </div>
            <div class="modal-body">
                <div class="settings-group">
                    <h4>🔧 Sensör Kalibrasyonu</h4>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Sıcaklık Ofseti</h5>
                            <p>Sensör sıcaklık düzeltme değeri</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="tempOffset" value="0" step="0.1">
                            <span class="unit-label">°C</span>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Nem Ofseti</h5>
                            <p>Sensör nem düzeltme değeri</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="humidityOffset" value="0" step="0.1">
                            <span class="unit-label">%</span>
                        </div>
                    </div>
                </div>
                <div class="settings-group">
                    <h4>⏱️ Zamanlayıcılar</h4>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Sensör Okuma Hızı</h5>
                            <p>Sensör örnekleme aralığı (ms)</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="sensorInterval" value="1000" step="100" min="500">
                            <span class="unit-label">ms</span>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Web Yenileme Hızı</h5>
                            <p>Arayüz güncelleme aralığı (ms)</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="webInterval" value="2000" step="500" min="1000">
                            <span class="unit-label">ms</span>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>OLED Yenileme Hızı</h5>
                            <p>Ekran güncelleme aralığı (ms)</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="oledInterval" value="500" step="100" min="200">
                            <span class="unit-label">ms</span>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Ekran Parlaklığı</h5>
                            <p>Cihaz ekranı arka ışık seviyesi</p>
                        </div>
                        <div class="setting-control">
                            <input type="range" id="brightness" min="10" max="100" step="5" value="100" style="width:120px;" oninput="document.getElementById('brightnessVal').textContent=this.value; onSettingsInputChange();">
                            <span class="unit-label"><span id="brightnessVal">100</span>%</span>
                        </div>
                    </div>
                    <div class="setting-item" style="display:none">
                        <div class="setting-info">
                            <h5>AP Zaman Aşımı</h5>
                            <p>WiFi bağlantı bekleme süresi (sn)</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="apTimeout" value="180" step="30" min="60">
                            <span class="unit-label">sn</span>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Geçmiş Kayıt Aralığı</h5>
                            <p>Dakikalık ortalama kayıt süresi (ms)</p>
                        </div>
                        <div class="setting-control">
                            <input type="number" class="input-number" id="historyInterval" value="60000" step="5000" min="10000">
                            <span class="unit-label">ms</span>
                        </div>
                    </div>
                </div>
                <div class="settings-group">
                    <h4>📺 TFT Ekran Döngüsü</h4>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Döngüdeki Ekranlar</h5>
                            <p>En az bir ekran seçili kalmalıdır</p>
                        </div>
                        <div class="setting-control" style="flex-direction: column; align-items: flex-start; gap: 8px;">
                            <label style="display:flex; align-items:center; gap:8px; cursor:pointer;">
                                <input type="checkbox" id="screenMain" checked style="width:18px; height:18px;"> Sıcaklık/Nem (Büyük Rakam)
                            </label>
                            <label style="display:flex; align-items:center; gap:8px; cursor:pointer;">
                                <input type="checkbox" id="screenGauge" checked style="width:18px; height:18px;"> Dairesel Gösterge
                            </label>
                            <label style="display:flex; align-items:center; gap:8px; cursor:pointer;">
                                <input type="checkbox" id="screenGraph" checked style="width:18px; height:18px;"> Grafik
                            </label>
                            <label style="display:flex; align-items:center; gap:8px; cursor:pointer;">
                                <input type="checkbox" id="screenStatus" checked style="width:18px; height:18px;"> Sistem Durumu
                            </label>
                        </div>
                    </div>
                </div>
                <div class="settings-group">
                    <h4>🔧 Sistem İşlemleri</h4>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Sistem Yeniden Başlatma</h5>
                            <p>Cihazı yeniden başlatır</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="restartDevice()">🔄 Yeniden Başlat</button>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Fabrika Ayarlarına Dön</h5>
                            <p>Tüm ayarları sıfırlar (dikkat!)</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="factoryResetDevice()" style="background: linear-gradient(135deg, #e74c3c 0%, #c0392b 100%);">⚠️ Sıfırla</button>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Yönetici Şifresi</h5>
                            <p>Ayar kaydı, yeniden başlatma ve sıfırlama için</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="changeAdminPass()">🔑 Şifre Değiştir</button>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Wi-Fi (AP) Şifresi</h5>
                            <p>Cihazın kendi ağının şifresi (değişince yeniden bağlanılır)</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="changeApPass()">📶 Wi-Fi Şifresi</button>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>OTA Şifresi</h5>
                            <p>/update sayfası (kullanıcı: admin). Ayarlanmazsa yönetici şifresi geçerli</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="changeOtaPass()">⬆️ OTA Şifresi</button>
                        </div>
                    </div>
                    <div class="setting-item">
                        <div class="setting-info">
                            <h5>Cihaz Saati</h5>
                            <p>İnternet yok: telefonun saatini cihaza gönderir</p>
                        </div>
                        <div class="setting-control">
                            <button class="btn-export btn-pdf" onclick="syncTimeNow()">🕒 Saati Eşitle</button>
                        </div>
                    </div>
                </div>
                <button class="btn-save" onclick="saveSettings()">💾 Ayarları Kaydet</button>
                <div id="settingsMsg" style="min-height: 24px; margin-top: 15px; font-weight: 500; text-align: center;"></div>
            </div>
        </div>
    </div>

    <!-- YAZDIRMA ALANI -->
    <div id="printableArea" style="display: none;">
        <div class="print-header">
            <h1 class="print-title">ÇAKIR ELEKTRONİK</h1>
            <h2 class="print-subtitle">REFERANS CİHAZI SERVİS RAPORU premium_wifi7 v7.0.1</h2>
            <div class="print-doc-info">Doküman No: REF-SRV-001 | Rev: 1.0</div>
        </div>
        <div class="print-info-box">
            <div class="print-info-grid">
                <span class="print-label">Rapor No:</span><span class="print-value" id="printReportNo">-</span>
                <span class="print-label">Tarih / Saat:</span><span class="print-value" id="printDate">-</span>
                <span class="print-label">Müşteri / Firma:</span><span class="print-value" id="printCustomer">-</span>
                <span class="print-label">Ölçüm Yeri:</span><span class="print-value" id="printLocation">-</span>
                <span class="print-label">Cihaz:</span><span class="print-value" id="printDevice">SHT45 Pro Elite</span>
                <span class="print-label">Seri No:</span><span class="print-value" id="printSerial">-</span>
                <span class="print-label">Teknisyen:</span><span class="print-value" id="printTechnician">Mehmet Çakır</span>
            </div>
            <div class="print-qr-box">
                <canvas id="printQrCanvas"></canvas>
                <div class="print-qr-caption">İletişim için<br>taratınız</div>
            </div>
        </div>
        <div class="print-section" id="printNotesSection" style="display: none;">
            <h3>📝 Notlar ve Açıklamalar</h3>
            <div id="printNotes" class="print-notes-box"></div>
        </div>
        <div class="print-section avoid-break">
            <h3>📊 Ölçüm İstatistikleri</h3>
            <div class="print-stats-grid">
                <div class="print-stat-box"><div class="print-stat-title">Sıcaklık Ortalama</div><div class="print-stat-value" id="printAvgTemp">--.- °C</div></div>
                <div class="print-stat-box"><div class="print-stat-title">Nem Ortalama</div><div class="print-stat-value" id="printAvgHum">--.- %</div></div>
                <div class="print-stat-box"><div class="print-stat-title">Sıcaklık Min / Max</div><div class="print-stat-value" id="printMinMaxTemp">--.- / --.- °C</div></div>
                <div class="print-stat-box"><div class="print-stat-title">Nem Min / Max</div><div class="print-stat-value" id="printMinMaxHum">--.- / --.- %</div></div>
            </div>
        </div>
        <div class="print-section avoid-break">
            <h3>📋 Son 10 Ölçüm Kaydı</h3>
            <table class="print-table">
                <thead><tr><th style="width:8%">Sıra</th><th style="width:22%">Zaman</th><th style="width:22%">Sıcaklık</th><th style="width:22%">Nem</th><th style="width:14%">Kalite</th><th style="width:12%">Durum</th></tr></thead>
                <tbody id="printTableBody"></tbody>
            </table>
        </div>
        <div class="print-signature-area">
            <div class="print-sig-box"><div class="print-sig-label">Teknisyen İmza / Onay</div></div>
            <div>
                <div class="print-stamp-box">KAŞE</div>
                <div class="print-sig-label" style="text-align:center; margin-top:4px;">Firma Kaşesi</div>
            </div>
            <div class="print-sig-box"><div class="print-sig-label">Müşteri İmza / Onay</div></div>
        </div>
        <div class="print-footer">
            <p><strong id="printFooterCompany">ÇAKIR ELEKTRONİK</strong> | Profesyonel Kalibrasyon ve Ölçüm Hizmetleri</p>
            <p id="printFooterContact">Mehmet ÇAKIR | 0536 328 99 62 | myfavoritess@gmail.com | Kayseri, Türkiye</p>
            <p>Bu rapor otomatik olarak SHT45 Pro Elite referans cihazı tarafından oluşturulmuştur.</p>
        </div>
        <div class="print-page-number">Sayfa 1/1</div>
    </div>


    <footer class="no-print">
        <div class="footer-content">
            <div class="footer-brand">
                <h3>SHT45 Pro Elite</h3>
                <p>Endüstriyel sınıf sensör teknolojisi ile geliştirilmiş profesyonel çevresel izleme sistemi.</p>
            </div>
            <div class="footer-contact">
                <h4>İletişim</h4>
                <div class="contact-item"><div class="contact-icon">👤</div><span><strong>Mehmet Çakır</strong></span></div>
                <div class="contact-item"><div class="contact-icon">📧</div><span>myfavoritess@gmail.com</span></div>
                <div class="contact-item"><div class="contact-icon">📱</div><span>0536 328 99 62</span></div>
                <div class="contact-item"><div class="contact-icon">📍</div><span>Kayseri, Türkiye</span></div>
            </div>
        </div>
        <div class="footer-bottom">
            <p>© 2026 <strong>Mehmet Çakır</strong> | Tüm Hakları Saklıdır | SHT45 Pro Elite premium_wifi7 v7.0.1</p>
        </div>
    </footer>
    <script>
)rawliteral";

// ============================================================================
// WEB_PAGE_PART2 - JAVASCRIPT
// ============================================================================

const char WEB_PAGE_PART2[] PROGMEM = R"rawliteral(
        // ========================================================================
        // RAPOR / ILETISIM BILGILERI - duzenlemek icin SADECE burayi degistirin.
        // Bu bilgiler hem rapor altbilgisinde hem de QR kodun (vCard) icinde kullanilir.
        // ========================================================================
        const REPORT_CONTACT = {
            name: "Mehmet ÇAKIR",
            phoneDisplay: "0536 328 99 62",
            phoneVCard: "+905363289962",   // vCard icin uluslararasi format (bosluksuz, basinda +90)
            email: "myfavoritess@gmail.com",
            company: "ÇAKIR ELEKTRONİK",
            location: "Kayseri, Türkiye"
        };

        const QUALITY_TXT = ['Mükemmel', 'İyi', 'Orta', 'Yetersiz örnek'];
        let chart;
        let currentRange = 10;
        let sensorData = { labels: [], temperature: [], humidity: [], quality: [] };
        let currentSettings = {
            tempOffset: 0, humidityOffset: 0, sensorInterval: 1000,
            webInterval: 2000, oledInterval: 500, apTimeout: 180, historyInterval: 60000, screenMask: 15, brightness: 100
        };
        let settingsModalOpen = false;
        let settingsInputsDirty = false;

        window.onload = function() {
            setTimeout(() => { document.getElementById('loadingScreen').classList.add('hidden'); }, 1500);
            try { initChart(); } catch (e) { console.error('Grafik baslatilamadi:', e); }
            updateClock();
            setInterval(updateClock, 1000);
            // Internet yok: once telefonun saatini cihaza gonder (cihaz saati ayarsizsa), sonra veriyi cek
            syncDeviceTime().catch(e => console.warn('Saat esitlenemedi:', e)).then(() => fetchData()).then(() => {
                window.dataFetchInterval = setInterval(fetchData, currentSettings.webInterval);
            });
        };

        function updateClock() {
            document.getElementById('liveClock').textContent =
                new Date().toLocaleTimeString('tr-TR', {hour12: false});
        }

        function updateGauge(id, value, max) {
            const gauge = document.getElementById(id);
            const circumference = 2 * Math.PI * 85;
            const percentage = Math.min(Math.max(value, 0), max) / max;
            gauge.style.strokeDashoffset = circumference - (percentage * circumference);
        }

        // ====================================================================
        // GOMULU HAFIF GRAFIK (Chart.js yerine) - harici kutuphane/CDN gerektirmez.
        // Tek ortak Y ekseni, iki seri (sicaklik/nem), gradyan dolgu, dokunma/fare ile ipucu kutusu.
        // ====================================================================
        const UI_FONT = "system-ui, -apple-system, 'Segoe UI', Roboto, Arial, sans-serif";
        function MiniChart(canvas) {
            this.cv = canvas;
            this.labels = [];
            this.series = [
                { label: 'Sıcaklık (°C)', short: 'Sıcaklık', unit: '°C', color: '#ff6b6b', rgb: '255,107,107', data: [] },
                { label: 'Nem (%)',       short: 'Nem',      unit: '%',  color: '#4ecdc4', rgb: '78,205,196',  data: [] }
            ];
            this.hover = -1;
            this.pad = { l: 46, r: 14, t: 40, b: 30 };
            this.w = 300; this.h = 300;
            const self = this;
            const move = function (e) { self.setHover(e); };
            canvas.addEventListener('pointermove', move);
            canvas.addEventListener('pointerdown', move);
            canvas.addEventListener('pointerleave', function () { self.hover = -1; self.draw(); });
            canvas.addEventListener('pointercancel', function () { self.hover = -1; self.draw(); });
            window.addEventListener('resize', function () { self.draw(); });
        }
        MiniChart.prototype.setData = function (labels, temps, hums) {
            this.labels = labels || [];
            this.series[0].data = temps || [];
            this.series[1].data = hums || [];
            if (this.hover >= this.labels.length) this.hover = -1;
            this.draw();
        };
        MiniChart.prototype.setHover = function (e) {
            const n = this.labels.length;
            if (n < 1) return;
            const r = this.cv.getBoundingClientRect();
            const x = e.clientX - r.left;
            const pw = this.w - this.pad.l - this.pad.r;
            let i = n > 1 ? Math.round((x - this.pad.l) / pw * (n - 1)) : 0;
            i = Math.max(0, Math.min(n - 1, i));
            if (i !== this.hover) { this.hover = i; this.draw(); }
        };
        MiniChart.prototype.draw = function () {
            const cv = this.cv, box = cv.parentElement;
            if (!box) return;
            const r = box.getBoundingClientRect();
            const w = Math.max(220, Math.floor(r.width)), h = Math.max(220, Math.floor(r.height));
            const dpr = window.devicePixelRatio || 1;
            this.w = w; this.h = h;
            cv.style.width = w + 'px'; cv.style.height = h + 'px';
            cv.width = Math.floor(w * dpr); cv.height = Math.floor(h * dpr);
            const ctx = cv.getContext('2d');
            ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
            ctx.clearRect(0, 0, w, h);
            const P = this.pad, pw = w - P.l - P.r, ph = h - P.t - P.b;
            const S = this.series, n = this.labels.length;

            // Gosterge (legend)
            ctx.font = '14px ' + UI_FONT; ctx.textBaseline = 'middle'; ctx.textAlign = 'left';
            let lx = P.l;
            for (let k = 0; k < S.length; k++) {
                ctx.fillStyle = S[k].color;
                ctx.beginPath(); ctx.arc(lx + 5, 16, 5, 0, Math.PI * 2); ctx.fill();
                ctx.fillStyle = 'rgba(255,255,255,0.7)';
                ctx.fillText(S[k].label, lx + 16, 16);
                lx += 16 + ctx.measureText(S[k].label).width + 22;
            }

            // Veri araligi (tek ortak eksen)
            const vals = [];
            for (let k = 0; k < S.length; k++) for (let i = 0; i < S[k].data.length; i++) {
                const v = S[k].data[i];
                if (v !== null && v !== undefined && isFinite(v)) vals.push(v);
            }
            if (!vals.length || n < 1) {
                ctx.fillStyle = 'rgba(255,255,255,0.5)'; ctx.textAlign = 'center';
                ctx.fillText('Veri bekleniyor...', w / 2, h / 2);
                return;
            }
            let lo = Math.min.apply(null, vals), hi = Math.max.apply(null, vals);
            if (hi - lo < 1) { lo -= 0.5; hi += 0.5; }
            const rough = (hi - lo) / 5, mag = Math.pow(10, Math.floor(Math.log10(rough))), nm = rough / mag;
            const step = (nm <= 1 ? 1 : nm <= 2 ? 2 : nm <= 5 ? 5 : 10) * mag;
            lo = Math.floor(lo / step) * step; hi = Math.ceil(hi / step) * step;
            const dec = Math.max(0, -Math.floor(Math.log10(step) + 1e-9));
            const xAt = function (i) { return n > 1 ? P.l + pw * i / (n - 1) : P.l + pw / 2; };
            const yAt = function (v) { return P.t + ph * (1 - (v - lo) / (hi - lo)); };

            // Izgara + Y etiketleri
            ctx.font = '12px ' + UI_FONT; ctx.textAlign = 'right';
            ctx.strokeStyle = 'rgba(255,255,255,0.07)'; ctx.lineWidth = 1;
            for (let v = lo; v <= hi + step / 2; v += step) {
                const y = Math.round(yAt(v)) + 0.5;
                ctx.beginPath(); ctx.moveTo(P.l, y); ctx.lineTo(P.l + pw, y); ctx.stroke();
                ctx.fillStyle = 'rgba(255,255,255,0.5)';
                ctx.fillText(v.toFixed(dec), P.l - 8, y);
            }
            // X etiketleri: genislige gore seyreltilir, uc etiketler grafik alanindan tasmaz ve birbirine binmez
            ctx.textAlign = 'center'; ctx.textBaseline = 'top';
            let maxW = 0;
            for (let i = 0; i < n; i++) maxW = Math.max(maxW, ctx.measureText(String(this.labels[i])).width);
            const slot = n > 1 ? pw / (n - 1) : pw;
            const every = Math.max(1, Math.ceil((maxW + 12 + maxW / 2) / slot));
            for (let i = 0; i < n; i += every) {
                ctx.fillStyle = 'rgba(255,255,255,0.5)';
                const cx = Math.max(P.l + maxW / 2, Math.min(P.l + pw - maxW / 2, xAt(i)));
                ctx.fillText(String(this.labels[i]), cx, P.t + ph + 8);
            }

            // Seriler
            const clampY = function (y) { return Math.max(P.t, Math.min(P.t + ph, y)); };
            for (let k = 0; k < S.length; k++) {
                const d = S[k].data;
                const grad = ctx.createLinearGradient(0, P.t, 0, P.t + ph);
                grad.addColorStop(0, 'rgba(' + S[k].rgb + ',0.3)');
                grad.addColorStop(1, 'rgba(' + S[k].rgb + ',0)');
                let i = 0;
                while (i < n) {
                    while (i < n && (d[i] === null || d[i] === undefined || !isFinite(d[i]))) i++;
                    const pts = [];
                    while (i < n && d[i] !== null && d[i] !== undefined && isFinite(d[i])) { pts.push({ x: xAt(i), y: yAt(d[i]) }); i++; }
                    if (!pts.length) break;
                    if (pts.length === 1) {
                        ctx.fillStyle = S[k].color; ctx.beginPath(); ctx.arc(pts[0].x, pts[0].y, 3.5, 0, Math.PI * 2); ctx.fill();
                        continue;
                    }
                    const path = new Path2D();
                    path.moveTo(pts[0].x, pts[0].y);
                    for (let j = 0; j < pts.length - 1; j++) {
                        const p0 = pts[j - 1] || pts[j], p1 = pts[j], p2 = pts[j + 1], p3 = pts[j + 2] || p2, t = 0.2;
                        path.bezierCurveTo(p1.x + (p2.x - p0.x) * t, clampY(p1.y + (p2.y - p0.y) * t),
                                           p2.x - (p3.x - p1.x) * t, clampY(p2.y - (p3.y - p1.y) * t), p2.x, p2.y);
                    }
                    const fill = new Path2D(path);
                    fill.lineTo(pts[pts.length - 1].x, P.t + ph); fill.lineTo(pts[0].x, P.t + ph); fill.closePath();
                    ctx.fillStyle = grad; ctx.fill(fill);
                    ctx.strokeStyle = S[k].color; ctx.lineWidth = 3; ctx.lineJoin = 'round'; ctx.lineCap = 'round';
                    ctx.stroke(path);
                }
            }

            // Ipucu kutusu (index modu)
            const hv = this.hover;
            if (hv >= 0 && hv < n) {
                const hx = xAt(hv);
                ctx.strokeStyle = 'rgba(255,255,255,0.25)'; ctx.lineWidth = 1;
                ctx.beginPath(); ctx.moveTo(hx, P.t); ctx.lineTo(hx, P.t + ph); ctx.stroke();
                const rows = [String(this.labels[hv])];
                for (let k = 0; k < S.length; k++) {
                    const v = S[k].data[hv];
                    if (v !== null && v !== undefined && isFinite(v)) {
                        ctx.fillStyle = S[k].color; ctx.beginPath(); ctx.arc(hx, yAt(v), 5, 0, Math.PI * 2); ctx.fill();
                        ctx.strokeStyle = '#fff'; ctx.lineWidth = 1.5; ctx.stroke();
                        rows.push(S[k].short + ': ' + v.toFixed(1) + ' ' + S[k].unit);
                    }
                }
                ctx.font = '13px ' + UI_FONT; ctx.textAlign = 'left'; ctx.textBaseline = 'middle';
                let bw = 0;
                for (let q = 0; q < rows.length; q++) bw = Math.max(bw, ctx.measureText(rows[q]).width);
                bw += 24; const bh = rows.length * 20 + 12;
                let bx = hx + 14; if (bx + bw > w - 4) bx = hx - 14 - bw; if (bx < 4) bx = 4;
                const by = P.t + 6;
                ctx.fillStyle = 'rgba(16,20,40,0.92)'; ctx.strokeStyle = 'rgba(255,255,255,0.15)'; ctx.lineWidth = 1;
                ctx.beginPath();
                const rr = 8;
                ctx.moveTo(bx + rr, by); ctx.arcTo(bx + bw, by, bx + bw, by + bh, rr); ctx.arcTo(bx + bw, by + bh, bx, by + bh, rr);
                ctx.arcTo(bx, by + bh, bx, by, rr); ctx.arcTo(bx, by, bx + bw, by, rr); ctx.closePath();
                ctx.fill(); ctx.stroke();
                for (let q = 0; q < rows.length; q++) {
                    ctx.fillStyle = q === 0 ? '#ffffff' : 'rgba(255,255,255,0.85)';
                    ctx.fillText(rows[q], bx + 12, by + 16 + q * 20);
                }
            }
        };

        function initChart() {
            chart = new MiniChart(document.getElementById('sensorChart'));
            chart.draw();
        }

        // ====================================================================
        // INTERNETSIZ SAAT: telefonun saatini cihaza gonder.
        // GET /api/time -> tek kullanimlik nonce; POST /api/time {epoch, nonce[, pass]}.
        // Cihaz saati ayarsizsa sifresiz kabul eder; ayarliysa yonetici sifresi ister (Ayarlar > Saati Esitle).
        // ====================================================================
        async function syncDeviceTime() {
            for (let attempt = 0; attempt < 2; attempt++) {
                const g = await fetch('/api/time', { cache: 'no-store' });
                if (!g.ok) throw new Error('HTTP ' + g.status);
                const info = await g.json();
                if (info.synced) return;                       // saat zaten ayarli
                const p = await fetch('/api/time', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ epoch: Math.floor(Date.now() / 1000), nonce: info.nonce })
                });
                if (p.ok) return;
                if (p.status !== 403) throw new Error('HTTP ' + p.status);   // 403 = nonce bayat: bir kez daha dene
            }
        }
        async function syncTimeNow() {
            try {
                const g = await fetch('/api/time', { cache: 'no-store' });
                const info = await g.json();
                const d = await adminPost('/api/time', { epoch: Math.floor(Date.now() / 1000), nonce: info.nonce });
                if (d.cancelled) return;
                alert('Cihaz saati telefonun saatine eşitlendi.');
                fetchData();
            } catch (error) { alert('Hata: ' + error.message); }
        }

        // Rapor QR'i: vCard metnini cihaza gonderir, cihaz (qrcode.h) modulleri dondurur, canvas'a cizilir
        async function drawVcardQr(canvas, text) {
            const r = await fetch('/api/qr?t=' + encodeURIComponent(text), { cache: 'no-store' });
            if (!r.ok) throw new Error('QR HTTP ' + r.status);
            const q = await r.json();
            const n = q.n, quiet = 2;
            const sc = Math.max(2, Math.floor(240 / (n + 2 * quiet)));
            const size = (n + 2 * quiet) * sc;
            canvas.width = size; canvas.height = size;
            const c = canvas.getContext('2d');
            c.fillStyle = '#ffffff'; c.fillRect(0, 0, size, size);
            c.fillStyle = '#000000';
            for (let y = 0; y < n; y++) for (let x = 0; x < n; x++)
                if (q.d.charCodeAt(y * n + x) === 49) c.fillRect((x + quiet) * sc, (y + quiet) * sc, sc, sc);
        }

        async function fetchData() {
            try {
                const response = await fetch('/api/live', { method: 'GET', headers: { 'Content-Type': 'application/json' } });
                if (!response.ok) throw new Error('HTTP hata: ' + response.status);
                const data = await response.json();
                const temp = data.tempValid ? data.temperature : null;
                const hum  = data.humValid  ? data.humidity    : null;
                document.getElementById('tempValue').textContent     = temp !== null ? temp.toFixed(1) : '--.-';
                document.getElementById('humidityValue').textContent = hum  !== null ? hum.toFixed(1)  : '--.-';
                if (temp !== null) updateGauge('tempGauge', temp, 50);
                if (hum  !== null) updateGauge('humidityGauge', hum, 100);
                if (data.settings && !settingsModalOpen && !settingsInputsDirty) {
                    currentSettings = {...currentSettings, ...data.settings};
                    document.getElementById('tempOffset').value      = currentSettings.tempOffset;
                    document.getElementById('humidityOffset').value  = currentSettings.humidityOffset;
                    document.getElementById('sensorInterval').value  = currentSettings.sensorInterval;
                    document.getElementById('webInterval').value     = currentSettings.webInterval;
                    document.getElementById('oledInterval').value    = currentSettings.oledInterval;
                    document.getElementById('apTimeout').value       = currentSettings.apTimeout;
                    document.getElementById('historyInterval').value = currentSettings.historyInterval || 60000;
                    const br = currentSettings.brightness !== undefined ? currentSettings.brightness : 100;
                    document.getElementById('brightness').value = br;
                    document.getElementById('brightnessVal').textContent = br;
                    const mask = currentSettings.screenMask !== undefined ? currentSettings.screenMask : 15;
                    document.getElementById('screenMain').checked   = !!(mask & 1);
                    document.getElementById('screenGauge').checked  = !!(mask & 2);
                    document.getElementById('screenGraph').checked  = !!(mask & 4);
                    document.getElementById('screenStatus').checked = !!(mask & 8);
                }
                if (data.recentHistory && data.recentHistory.length > 0) {
                    processHistoryData(data.recentHistory, currentRange);
                }
            } catch (error) {
                console.error('Veri hatasi:', error);
                document.getElementById('tempValue').textContent     = 'HATA';
                document.getElementById('humidityValue').textContent = 'HATA';
            }
        }

        function processHistoryData(history, rangeMinutes) {
            const now = Math.floor(Date.now() / 1000);
            const cutoff = now - (rangeMinutes * 60);
            let filtered = history.filter(h => h.time >= cutoff);
            if (filtered.length < 5 && history.length > 0) filtered = history.slice(-rangeMinutes);
            const temps = filtered.map(h => h.temp).filter(t => t !== null);
            const hums  = filtered.map(h => h.hum).filter(h => h !== null);
            if (temps.length > 0) {
                document.getElementById('tempMin').textContent = Math.min(...temps).toFixed(1) + '°C';
                document.getElementById('tempMax').textContent = Math.max(...temps).toFixed(1) + '°C';
            }
            if (hums.length > 0) {
                document.getElementById('humidityMin').textContent = Math.min(...hums).toFixed(1) + '%';
                document.getElementById('humidityMax').textContent = Math.max(...hums).toFixed(1) + '%';
            }
            sensorData.labels = filtered.map((h, idx) => {
                if (!h.time || h.time < 1000000000) return '#' + (idx + 1);   // saat senkronu oncesi kayit
                const date = new Date(h.time * 1000);
                return date.toLocaleTimeString('tr-TR', {hour: '2-digit', minute:'2-digit'});
            });
            sensorData.temperature = filtered.map(h => h.temp);
            sensorData.humidity    = filtered.map(h => h.hum);
            sensorData.quality     = filtered.map(h => h.quality);
            document.getElementById('dataCount').textContent = filtered.length + ' veri noktasi (' + rangeMinutes + ' dk)';
            if (chart) chart.setData(sensorData.labels, sensorData.temperature, sensorData.humidity);
        }

        function setTimeRange(minutes, btn) {
            currentRange = minutes;
            document.querySelectorAll('.time-btn').forEach(b => b.classList.remove('active'));
            if (btn) btn.classList.add('active');
            fetch('/api/history?min=' + minutes)
                .then(r => r.json())
                .then(data => { if (data.data && data.data.length > 0) processHistoryData(data.data, minutes); })
                .catch(err => console.error('Gecmis veri hatasi:', err));
        }

        function openReportModal() {
            const now = new Date();
            document.getElementById('reportDate').value = now.toLocaleString('tr-TR');
            const dateStr = now.getFullYear() + String(now.getMonth()+1).padStart(2,'0') + String(now.getDate()).padStart(2,'0');
            document.getElementById('reportNo').value = 'CR-' + dateStr + '-001';
            document.getElementById('reportModal').classList.add('active');
        }
        function closeReportModal() { document.getElementById('reportModal').classList.remove('active'); }

        async function generatePrintableReport() {
            const reportNo = document.getElementById('reportNo').value || 'CR-2026-001';
            const reportDate = document.getElementById('reportDate').value;
            const customerName = document.getElementById('customerName').value || '-';
            const deviceName = document.getElementById('deviceName').value || 'SHT45 Pro Elite';
            const deviceSerial = document.getElementById('deviceSerial').value || '-';
            const location = document.getElementById('measurementLocation').value || '-';
            const technician = document.getElementById('technicianName').value || 'Mehmet Çakır';
            const notes = document.getElementById('notes').value;

            document.getElementById('printReportNo').textContent = reportNo;
            document.getElementById('printDate').textContent = reportDate;
            document.getElementById('printCustomer').textContent = customerName;
            document.getElementById('printDevice').textContent = deviceName;
            document.getElementById('printSerial').textContent = deviceSerial;
            document.getElementById('printLocation').textContent = location;
            document.getElementById('printTechnician').textContent = technician;

            // Footer, tek kaynaktan (REPORT_CONTACT) dolduruluyor
            document.getElementById('printFooterCompany').textContent = REPORT_CONTACT.company;
            document.getElementById('printFooterContact').textContent =
                REPORT_CONTACT.name + ' | ' + REPORT_CONTACT.phoneDisplay + ' | ' +
                REPORT_CONTACT.email + ' | ' + REPORT_CONTACT.location;

            if (notes && notes.trim() !== '') {
                document.getElementById('printNotes').textContent = notes;
                document.getElementById('printNotesSection').style.display = 'block';
            } else {
                document.getElementById('printNotesSection').style.display = 'none';
            }

            const temps = sensorData.temperature.filter(t => t !== null);
            const hums  = sensorData.humidity.filter(h => h !== null);

            if (temps.length > 0) {
                const avgT = temps.reduce((a,b) => a+b, 0) / temps.length;
                const minT = Math.min(...temps), maxT = Math.max(...temps);
                document.getElementById('printAvgTemp').textContent = avgT.toFixed(1) + ' °C';
                document.getElementById('printMinMaxTemp').textContent = minT.toFixed(1) + ' / ' + maxT.toFixed(1) + ' °C';
            } else {
                document.getElementById('printAvgTemp').textContent = '--.- °C';
                document.getElementById('printMinMaxTemp').textContent = '--.- / --.- °C';
            }
            if (hums.length > 0) {
                const avgH = hums.reduce((a,b) => a+b, 0) / hums.length;
                const minH = Math.min(...hums), maxH = Math.max(...hums);
                document.getElementById('printAvgHum').textContent = avgH.toFixed(1) + ' %';
                document.getElementById('printMinMaxHum').textContent = minH.toFixed(1) + ' / ' + maxH.toFixed(1) + ' %';
            } else {
                document.getElementById('printAvgHum').textContent = '--.- %';
                document.getElementById('printMinMaxHum').textContent = '--.- / --.- %';
            }

            const tbody = document.getElementById('printTableBody');
            tbody.innerHTML = '';
            const totalRecords = sensorData.labels.length;
            const startIdx = Math.max(0, totalRecords - 10);
            for (let i = startIdx; i < totalRecords; i++) {
                const row = document.createElement('tr');
                const tempVal = sensorData.temperature[i], humVal = sensorData.humidity[i];
                const qv = sensorData.quality[i];
                const quality = (tempVal != null && humVal != null) ? (QUALITY_TXT[qv] !== undefined ? QUALITY_TXT[qv] : '-') : 'Veri Yok';
                const status = (tempVal !== null && humVal !== null) ? 'Geçerli' : 'Eksik';
                row.innerHTML = '<td>' + (i-startIdx+1) + '</td><td>' + sensorData.labels[i] + '</td>' +
                    '<td>' + (tempVal != null ? tempVal.toFixed(1) + ' °C' : '--.- °C') + '</td>' +
                    '<td>' + (humVal != null ? humVal.toFixed(1) + ' %' : '--.- %') + '</td>' +
                    '<td>' + quality + '</td><td>' + status + '</td>';
                tbody.appendChild(row);
            }

            // Iletisim karti (vCard) QR kodu - taranan kisi rehberine dogrudan kaydedebilsin
            const vcard = 'BEGIN:VCARD\nVERSION:3.0\nN:;' + REPORT_CONTACT.name + ';;;\nFN:' + REPORT_CONTACT.name +
                '\nORG:' + REPORT_CONTACT.company + '\nTEL;TYPE=CELL:' + REPORT_CONTACT.phoneVCard +
                '\nEMAIL:' + REPORT_CONTACT.email + '\nADR:;;;' + REPORT_CONTACT.location + ';;;\nEND:VCARD';
            try {
                const qrCanvas = document.getElementById('printQrCanvas');
                await drawVcardQr(qrCanvas, vcard);
            } catch (err) {
                console.error('QR kod olusturulamadi:', err);
            }

            closeReportModal();
            setTimeout(() => window.print(), 300);
        }

        function openSettings() {
            settingsModalOpen = true;
            settingsInputsDirty = false;
            const modal = document.getElementById('settingsModal');
            modal.classList.add('active');
            const inputs = modal.querySelectorAll('input[type="number"], input[type="checkbox"]');
            inputs.forEach(input => {
                input.addEventListener('focus', onSettingsInputFocus);
                input.addEventListener('input', onSettingsInputChange);
                input.addEventListener('change', onSettingsInputChange);
            });
        }
        function onSettingsInputFocus() { settingsInputsDirty = true; }
        function onSettingsInputChange() { settingsInputsDirty = true; }
        function closeSettings() {
            settingsModalOpen = false;
            settingsInputsDirty = false;
            document.getElementById('settingsModal').classList.remove('active');
            document.getElementById('settingsMsg').textContent = '';
            const modal = document.getElementById('settingsModal');
            const inputs = modal.querySelectorAll('input[type="number"], input[type="checkbox"]');
            inputs.forEach(input => {
                input.removeEventListener('focus', onSettingsInputFocus);
                input.removeEventListener('input', onSettingsInputChange);
                input.removeEventListener('change', onSettingsInputChange);
            });
        }

        function askInput(title, hint, secret, isErr) {
            return new Promise(function (resolve) {
                const ov = document.createElement('div');
                ov.style.cssText = 'position:fixed;top:0;left:0;right:0;bottom:0;background:rgba(0,0,0,.7);z-index:99999;display:flex;align-items:center;justify-content:center;padding:16px;';
                const box = document.createElement('div');
                box.style.cssText = 'background:#111c33;color:#fff;border:1px solid #2b3a5c;border-radius:14px;padding:20px;width:100%;max-width:320px;box-sizing:border-box;';
                const h = document.createElement('div');
                h.style.cssText = 'font-weight:600;font-size:17px;margin-bottom:6px;';
                h.textContent = title;
                const p = document.createElement('div');
                p.style.cssText = 'font-size:13px;min-height:18px;margin-bottom:8px;color:' + (isErr ? '#fca5a5' : '#94a3b8') + ';';
                p.textContent = hint || '';
                const inp = document.createElement('input');
                inp.type = secret ? 'password' : 'text';
                inp.autocomplete = secret ? 'current-password' : 'off';
                inp.style.cssText = 'width:100%;box-sizing:border-box;padding:10px;border-radius:8px;border:1px solid #2b3a5c;background:#0b1426;color:#fff;font-size:16px;';
                const row = document.createElement('div');
                row.style.cssText = 'display:flex;gap:8px;margin-top:14px;';
                const bc = document.createElement('button');
                bc.textContent = 'İptal';
                bc.style.cssText = 'flex:1;padding:10px;border-radius:8px;border:1px solid #2b3a5c;background:transparent;color:#cbd5e1;font-size:15px;cursor:pointer;';
                const bo = document.createElement('button');
                bo.textContent = 'Onayla';
                bo.style.cssText = 'flex:1;padding:10px;border-radius:8px;border:0;background:#10b981;color:#04130c;font-size:15px;font-weight:600;cursor:pointer;';
                function done(v) { document.body.removeChild(ov); resolve(v); }
                bc.onclick = function () { done(null); };
                bo.onclick = function () { done(inp.value); };
                inp.onkeydown = function (e) {
                    if (e.key === 'Enter') done(inp.value);
                    else if (e.key === 'Escape') done(null);
                };
                row.appendChild(bc);
                row.appendChild(bo);
                box.appendChild(h);
                box.appendChild(p);
                box.appendChild(inp);
                box.appendChild(row);
                ov.appendChild(box);
                document.body.appendChild(ov);
                setTimeout(function () { inp.focus(); }, 50);
            });
        }

        async function adminPost(url, payload) {
            let pass = null;
            try { pass = sessionStorage.getItem('adm'); } catch (e) {}
            let err = '';
            for (let attempt = 0; attempt < 3; attempt++) {
                if (!pass) {
                    pass = await askInput('Yönetici şifresi', err || 'Bu işlem için şifre gerekli', true, !!err);
                    if (pass === null) return {cancelled: true};
                }
                const r = await fetch(url, {
                    method: 'POST',
                    headers: {'Content-Type': 'application/json'},
                    body: JSON.stringify(Object.assign({}, payload, {pass: pass}))
                });
                let data = {};
                try { data = await r.json(); } catch (e) {}
                if (r.status === 401) {
                    pass = null;
                    err = 'Şifre hatalı, tekrar deneyin';
                    try { sessionStorage.removeItem('adm'); } catch (e) {}
                    continue;
                }
                if (!r.ok) throw new Error(data.error || ('Sunucu hatası (' + r.status + ')'));
                try { sessionStorage.setItem('adm', pass); } catch (e) {}
                return data;
            }
            throw new Error('Şifre doğrulanamadı');
        }

        async function saveSettings() {
            const msg = document.getElementById('settingsMsg');

            let screenMask = 0;
            if (document.getElementById('screenMain').checked)   screenMask |= 1;
            if (document.getElementById('screenGauge').checked)  screenMask |= 2;
            if (document.getElementById('screenGraph').checked)  screenMask |= 4;
            if (document.getElementById('screenStatus').checked) screenMask |= 8;
            if (screenMask === 0) {
                msg.textContent = '❌ En az bir ekran seçili olmalı!';
                msg.style.color = '#ef4444';
                return;
            }

            msg.textContent = 'Kaydediliyor...';
            msg.style.color = 'var(--text-secondary)';
            const settings = {
                temp: parseFloat(document.getElementById('tempOffset').value) || 0,
                hum: parseFloat(document.getElementById('humidityOffset').value) || 0,
                sensorInterval: parseInt(document.getElementById('sensorInterval').value) || 1000,
                webInterval: parseInt(document.getElementById('webInterval').value) || 2000,
                oledInterval: parseInt(document.getElementById('oledInterval').value) || 500,
                apTimeout: parseInt(document.getElementById('apTimeout').value) || 180,
                historyInterval: parseInt(document.getElementById('historyInterval').value) || 60000,
                screenMask: screenMask,
                brightness: parseInt(document.getElementById('brightness').value) || 100
            };
            try {
                const data = await adminPost('/api/settings', settings);
                if (data.cancelled) {
                    msg.textContent = 'İptal edildi';
                    msg.style.color = 'var(--text-secondary)';
                    return;
                }
                settingsInputsDirty = false;
                currentSettings = {...currentSettings, ...settings};
                msg.textContent = '✅ Ayarlar kaydedildi!';
                msg.style.color = '#10b981';
                setTimeout(() => { closeSettings(); location.reload(); }, 1200);
            } catch (error) {
                msg.textContent = '❌ Hata: ' + error.message;
                msg.style.color = '#ef4444';
            }
        }

        async function restartDevice() {
            if (!confirm('Cihaz yeniden baslatilacak. Emin misiniz?')) return;
            try {
                const d = await adminPost('/api/restart', {});
                if (d.cancelled) return;
                alert('Cihaz yeniden baslatiliyor...');
            } catch (error) { alert('Hata: ' + error.message); }
        }
        async function factoryResetDevice() {
            if (!confirm('⚠️ TUM AYARLAR SIFIRLANACAK! Bu islem geri alinamaz. Emin misiniz?')) return;
            try {
                const d = await adminPost('/api/reset', {});
                if (d.cancelled) return;
                try { sessionStorage.removeItem('adm'); } catch (e) {}
                alert('Fabrika ayarlarina donuluyor. Yonetici sifresi varsayilana doner.');
            } catch (error) { alert('Hata: ' + error.message); }
        }
        async function changeAdminPass() {
            const np = await askInput('Yeni yönetici şifresi', '6-32 karakter', false, false);
            if (np === null) return;
            if (np.length < 6 || np.length > 32) { alert('Sifre 6-32 karakter olmali.'); return; }
            try {
                const d = await adminPost('/api/settings', {adminPass: np});
                if (d.cancelled) return;
                try { sessionStorage.setItem('adm', np); } catch (e) {}
                alert('Sifre degistirildi. Cihaz yeniden baslatiliyor.');
            } catch (error) { alert('Hata: ' + error.message); }
        }

        async function changeApPass() {
            const np = await askInput('Yeni Wi-Fi (AP) şifresi', '8-24 karakter: harf, rakam ve - _ . @ # ! + =', false, false);
            if (np === null) return;
            if (!/^[A-Za-z0-9._@#!+=-]{8,24}$/.test(np)) { alert('Şifre 8-24 karakter olmalı; yalnızca harf, rakam ve - _ . @ # ! + = kullanılabilir.'); return; }
            if (!confirm('Cihaz yeniden başlayacak ve Wi-Fi şifresi değişecek. Telefonu yeni şifreyle (veya cihaz ekranındaki yeni QR ile) yeniden bağlamanız gerekir. Devam edilsin mi?')) return;
            try {
                const d = await adminPost('/api/settings', {apPass: np});
                if (d.cancelled) return;
                alert('Wi-Fi şifresi değişti. Cihaz yeniden başlatılıyor; ağa yeni şifreyle yeniden bağlanın.');
            } catch (error) { alert('Hata: ' + error.message); }
        }
        async function changeOtaPass() {
            const np = await askInput('Yeni OTA şifresi', '6-32 karakter (kullanıcı adı: admin)', false, false);
            if (np === null) return;
            if (np.length < 6 || np.length > 32) { alert('Şifre 6-32 karakter olmalı.'); return; }
            try {
                const d = await adminPost('/api/settings', {otaPass: np});
                if (d.cancelled) return;
                alert('OTA şifresi değişti. Cihaz yeniden başlatılıyor.');
            } catch (error) { alert('Hata: ' + error.message); }
        }

        function exportCSV() {
            let csv = 'Zaman,Sicaklik(C),Nem(%)\n';
            for (let i = 0; i < sensorData.labels.length; i++) {
                csv += sensorData.labels[i] + ',' + (sensorData.temperature[i] || '') + ',' + (sensorData.humidity[i] || '') + '\n';
            }
            const blob = new Blob([csv], {type: 'text/csv'});
            const url = URL.createObjectURL(blob);
            const a = document.createElement('a');
            a.href = url; a.download = 'SHT45_Olcum_' + new Date().toISOString().slice(0,10) + '.csv'; a.click();
        }

        document.getElementById('settingsModal').addEventListener('click', function(e) { if (e.target === this) closeSettings(); });
        document.getElementById('reportModal').addEventListener('click', function(e) { if (e.target === this) closeReportModal(); });
    </script>
</body>
</html>
)rawliteral";

// ============================================================================
// BOLUM 8: FONKSIYON PROTOTIPLERI
// ============================================================================

void sendWebPage();
bool initDisplay();
bool initSHT45(bool warmup = true);
void backfillTimestamps();
void scanI2C();
void readSensors();
void processMinuteAverage();
float calculateStdDev(const float* values, size_t count);
size_t filterOutliers(const float* input, size_t count, float* output);
void applyCalibration();
void loadAllSettings();
void saveAllSettings();
void factoryReset();
void setupWebServer();
void handleRoot();
void handleData();
void handleHistory();
void handleCalibration();
void handleSettings();
void handleRestart();
void handleReset();
void logMessage(const char* msg);
uint32_t getEpochTime();
bool isTimeSynced();
void initWatchdog();
void logResetReason();
void getTimeHM(char* out, size_t n);
void advanceScreen();
void serviceWiFiEvents();
void updateRSSI(unsigned long now);
void applyBrightness();
bool authorizeAdmin(const char* pass);

// ST7789 Apple Watch tarzi ekran fonksiyonlari
void drawSplashScreen();
void splashStatus(const char* msg, uint16_t color);
void splashProgress(float outer, float mid, float inner, const char* msg, uint16_t color);
void drawMainDigital(bool fullRedraw);
void drawDualGauge(bool fullRedraw);
void drawGraphScreen(bool fullRedraw);
void drawStatusScreen(bool fullRedraw);
void drawAPInfoScreen(bool fullRedraw);
void drawUrlInfoScreen(bool fullRedraw);
void drawStatusBar(bool force);
void drawWifiBars(int16_t x, int16_t y, int8_t rssi);

void drawCenteredText(const char* text, int16_t y, uint16_t color, uint8_t size);
void drawCenteredNumber(float value, int16_t y, uint16_t color, uint8_t size);
void updateScreen();
void handleButton();
void initWiFi();

bool startAccessPoint();
void ensureSecrets();
void loadCredentials();
void handleTimeGet();
void handleTimePost();
void handleQr();

// ============================================================================
// BOLUM 9: SETUP
// ============================================================================

void setup() {
    Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
    Serial.setTxTimeoutMs(0);   // USB bagli degilken Serial yazimi dongu bloklamasin
#endif
    delay(100);
    const unsigned long bootMs = millis();
    logMessage("\n========================================");
    logMessage("CAKIR REFERANS CIHAZI " FW_PRODUCT " v" FW_VERSION " (KALICI AP)");
    logMessage("Apple Watch UI | ST7789 IPS | SHT45");
    logMessage("Claude/Anthropic destegiyle gelistirildi");
    logMessage("========================================");
    logResetReason();

    pinMode(Hardware::TFT_BL, OUTPUT);
    digitalWrite(Hardware::TFT_BL, LOW);
    pinMode(Hardware::TFT_DC, OUTPUT);
    digitalWrite(Hardware::TFT_DC, HIGH);
    pinMode(Hardware::TFT_RES, OUTPUT);
    digitalWrite(Hardware::TFT_RES, HIGH);
    pinMode(Hardware::BUTTON_PIN, INPUT_PULLUP);  // opsiyonel fiziksel buton

    g_intervals.setDefaults();
    g_calibration.setDefaults();
    g_params.setDefaults();
    loadAllSettings();

    logMessage("Ayarlar yuklendi.");
    I2C_Wire.begin(Hardware::SDA_PIN, Hardware::SCL_PIN, Hardware::I2C_FREQ);
    scanI2C();

    SPI2.begin(Hardware::TFT_SCK, -1, Hardware::TFT_SDA, -1);
    bool displayOk = initDisplay();
    if (!displayOk) {
        logMessage("HATA: ST7789 baslatilamadi!");
    } else {
        logMessage("ST7789 basarili. 240x240 IPS");
        drawSplashScreen();
        splashProgress(0.25f, 0.15f, 0.08f, "Ekran hazir", CZ_GRAY);
    }

    g_sensorConnected = initSHT45();
    if (displayOk) {
        if (g_sensorConnected) splashProgress(0.55f, 0.40f, 0.25f, "Sensor hazir", CZ_EMERALD);
        else                   splashProgress(0.55f, 0.40f, 0.25f, "Sensor HATA", CZ_RED);
        splashProgress(0.70f, 0.50f, 0.30f, "AP baslatiliyor...", CZ_ICE_BLUE);
    }

    initWiFi();
    serviceWiFiEvents();
    if (displayOk) {
        if (g_currentState == SystemState::AP_MODE)
            splashProgress(1.0f, 0.78f, 0.56f, "AP hazir", CZ_EMERALD);
        else
            splashProgress(1.0f, 0.78f, 0.56f, "AP HATA", CZ_RED);
        delay(400);               // son durum bir an gorunsun
    }
    g_lastScreenSwitch = bootMs;  // splash suresi acilistan itibaren sayilir (cift bekleme yok)
    logMessage("Setup tamamlandi.");
    initWatchdog();   // en son: kurulumdaki uzun beklemeler (WiFi baglanma vb.) izlenmez
}

// ============================================================================
// BOLUM 10: LOOP
// ============================================================================

void loop() {
    unsigned long currentMillis = millis();
    if (g_webStarted) g_server.handleClient();
    if (g_dnsStarted) g_dns.processNextRequest();
    handleButton();

    serviceWiFiEvents();
    updateRSSI(currentMillis);

    if ((currentMillis - g_lastSensorRead) >= g_intervals.sensorReadMs) {
        g_lastSensorRead = currentMillis;
        readSensors();
        g_sensorDataUpdated = true;
    }

    processMinuteAverage();

    if ((currentMillis - g_lastOledUpdate) >= g_intervals.oledRefreshMs) {
        g_lastOledUpdate = currentMillis;
        updateScreen();
    }
    delay(1);   // CPU'yu bos birak (isinma/guc); zamanlamalar millis() tabanli oldugu icin etkilenmez
}

// ============================================================================
// BOLUM 11: ST7789 PREMIUM UI
// ============================================================================

// Algisal (kareli) egri: dusuk yuzdelerde de ince ayar yapilabilsin
void applyBrightness() {
    uint32_t duty = ((uint32_t)g_brightness * g_brightness * 255UL) / 10000UL;
    if (duty < 3) duty = 3;
    if (duty > 255) duty = 255;
    ledcWrite(Hardware::TFT_BL, duty);
}

bool initDisplay() {
    g_display.init(240, 240, SPI_MODE3);
    g_display.setRotation(0);
    g_display.fillScreen(ST77XX_BLACK);
    g_display.setTextWrap(false);

    // ESP32-C3 Core 3.0+ uyumlu LEDC API
    ledcAttach(Hardware::TFT_BL, 5000, 8);
    applyBrightness();
    return true;
}

uint8_t wifiBarCount(int rssi) {
    if (rssi >= -50) return 5;
    if (rssi >= -60) return 4;
    if (rssi >= -70) return 3;
    if (rssi >= -80) return 2;
    return 1;
}

void drawWifiBars(int16_t x, int16_t y, int8_t rssi) {
    // 5 dikey cubuk, artan yukseklikte. rssi dBm cinsinden (negatif, 0'a yaklastikca guclu)
    uint8_t activeBars = wifiBarCount(rssi);

    for (uint8_t i = 0; i < 5; i++) {
        int16_t barH = 4 + i * 2;           // 4,6,8,10,12 px yukseklik
        int16_t barX = x + i * 5;
        int16_t barY = y + (12 - barH);     // hepsi ayni tabana otursun
        uint16_t col = (i < activeBars) ? CZ_EMERALD : CZ_DARK_GRAY;
        g_display.fillRect(barX, barY, 3, barH, col);
    }
}

void drawStatusBar(bool force) {
    // Saat / WiFi / durum noktasi ayri ayri cizilir ve sadece degistiginde guncellenir (titreme yok).
    static char    lastTime[8] = "";
    static int16_t lastWifiKey = -1;
    static int16_t lastDotKey  = -1;

    if (force) {
        g_display.fillRect(0, 0, 240, 24, CZ_DARK_NAVY);
        g_display.drawFastHLine(0, 24, 240, CZ_DARK_GRAY);
        lastTime[0] = '\0';
        lastWifiKey = -1;
        lastDotKey  = -1;
    }

    // --- SAAT ---
    char tbuf[8];
    getTimeHM(tbuf, sizeof(tbuf));
    static bool lastSync = false;
    if (strcmp(tbuf, lastTime) != 0 || lastSync != g_timeSynced) {
        snprintf(lastTime, sizeof(lastTime), "%s", tbuf);
        lastSync = g_timeSynced;
        g_display.fillRect(0, 0, 140, 24, CZ_DARK_NAVY);
        g_display.setTextSize(2);
        g_display.setTextColor(g_timeSynced ? CZ_WHITE : CZ_AMBER);   // sari = gecici (senkronsuz) saat
        g_display.setCursor(8, 4);
        g_display.print(tbuf);
    }

    // --- WiFi ---
    const int16_t wx = 150;
    bool staUp = (WiFi.status() == WL_CONNECTED);
    int rssi = 0;
    int16_t wifiKey;
    if (staUp) { rssi = g_rssi; wifiKey = wifiBarCount(rssi); }
    else if (g_currentState == SystemState::AP_MODE) wifiKey = 10;
    else wifiKey = 11;
    if (wifiKey != lastWifiKey) {
        lastWifiKey = wifiKey;
        g_display.fillRect(140, 0, 80, 24, CZ_DARK_NAVY);
        if (staUp) {
            drawWifiBars(wx, 6, rssi);
        } else if (wifiKey == 10) {
            g_display.setTextSize(1);
            g_display.setCursor(wx, 8);
            g_display.setTextColor(CZ_ORANGE);
            g_display.print("AP");
        } else {
            g_display.setTextSize(1);
            g_display.setCursor(wx, 8);
            g_display.setTextColor(CZ_GRAY);
            g_display.print("X");
        }
    }

    // --- Sensor/stabilite noktasi: kirmizi yanip soner = sensor koptu (en oncelikli uyari) ---
    int16_t dotKey;
    if (!g_sensorConnected)      dotKey = ((millis() / 300) % 2) ? 100 : 101;
    else if (g_isStabilized)     dotKey = ((millis() / 500) % 2) ? 200 : 201;
    else                         dotKey = 300;
    if (dotKey != lastDotKey) {
        lastDotKey = dotKey;
        g_display.fillRect(220, 0, 20, 24, CZ_DARK_NAVY);
        if (dotKey == 100)      g_display.fillCircle(230, 12, 4, CZ_RED);
        else if (dotKey == 101) g_display.fillCircle(230, 12, 4, CZ_DARK_GRAY);
        else if (dotKey == 200) g_display.fillCircle(230, 12, 3, CZ_EMERALD);
        else if (dotKey == 201) g_display.fillCircle(230, 12, 3, CZ_DARK_GRAY);
        else                    g_display.fillCircle(230, 12, 3, CZ_ORANGE);
    }
}

void drawCenteredText(const char* text, int16_t y, uint16_t color, uint8_t size) {
    int16_t x1, y1; uint16_t w, h;
    g_display.setTextSize(size);
    g_display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    g_display.setCursor((240 - w) / 2, y);
    g_display.setTextColor(color);
    g_display.print(text);
}

void drawCenteredNumber(float value, int16_t y, uint16_t color, uint8_t size) {
    char buf[16];
    if (isnan(value)) {
        snprintf(buf, sizeof(buf), "--.-");
    } else {
        snprintf(buf, sizeof(buf), "%.1f", value);
    }
    drawCenteredText(buf, y, color, size);
}

// ---------------------------------------------------------------------------
// Ortak yardimcilar: ASCII donusumu, IP metni, ikonlar
// ---------------------------------------------------------------------------
char g_ssidBuf[34] = "";

// Ekran fontu (CP437) Turkce harf icermez. UTF-8 -> ASCII:
//  ş,ı,ğ,ü,ö,ç,İ,Ş,Ğ,Ü,Ö,Ç ve â,î,û (+ buyukleri), diger Latin-1 aksanli harfler, tipografik isaretler.
//  Taninmayan karakter '?' olur.
static char foldLatin1(uint8_t d) {            // U+00C0..U+00FF (UTF-8: C3 80..BF)
    static const char T[64] = {
        'A','A','A','A','A','A','A','C','E','E','E','E','I','I','I','I',   // C0-CF
        'D','N','O','O','O','O','O','x','O','U','U','U','U','Y','P','s',   // D0-DF
        'a','a','a','a','a','a','a','c','e','e','e','e','i','i','i','i',   // E0-EF
        'd','n','o','o','o','o','o','/','o','u','u','u','u','y','p','y'    // F0-FF
    };
    return (d >= 0x80 && d <= 0xBF) ? T[d - 0x80] : '?';
}

void sanitizeAscii(const char* in, char* out, size_t n) {
    if (n == 0) return;
    size_t o = 0;
    size_t i = 0;
    while (in[i] && o + 1 < n) {
        uint8_t c = (uint8_t)in[i];
        if (c < 0x80) {
            out[o++] = (c >= 32 && c < 127) ? (char)c : '?';
            i++;
            continue;
        }
        uint8_t len = (c >= 0xF0) ? 4 : (c >= 0xE0) ? 3 : (c >= 0xC0) ? 2 : 1;
        uint8_t d1 = in[i + 1] ? (uint8_t)in[i + 1] : 0;
        uint8_t d2 = (d1 && in[i + 2]) ? (uint8_t)in[i + 2] : 0;
        char rep = '?';
        if (len == 2 && d1) {
            if (c == 0xC3) {
                rep = foldLatin1(d1);                       // ç ö ü â î û é ñ ...
            } else if (c == 0xC4) {
                if (d1 == 0x9F) rep = 'g'; else if (d1 == 0x9E) rep = 'G';   // ğ Ğ
                else if (d1 == 0xB1) rep = 'i'; else if (d1 == 0xB0) rep = 'I'; // ı İ
            } else if (c == 0xC5) {
                if (d1 == 0x9F) rep = 's'; else if (d1 == 0x9E) rep = 'S';   // ş Ş
            } else if (c == 0xC2) {
                if (d1 == 0xA0) rep = ' ';                  // bolunmez bosluk
                else if (d1 == 0xB0) rep = 'o';             // derece isareti
            }
        } else if (len == 3 && d1 == 0x80 && d2) {          // U+2010..U+2026 genel noktalama
            if (d2 == 0x98 || d2 == 0x99) rep = '\'';       // ‘ ’
            else if (d2 == 0x9C || d2 == 0x9D) rep = '"';   // “ ”
            else if (d2 >= 0x90 && d2 <= 0x95) rep = '-';   // - – —
            else if (d2 == 0xA6) rep = '.';                 // …
        } else if (len == 3 && c == 0xE2 && d1 == 0x82 && d2 == 0xAC) {
            rep = 'E';                                      // €
        }
        out[o++] = rep;
        for (uint8_t k = 0; k < len && in[i]; k++) i++;
    }
    out[o] = '\0';
}

void ipToStr(const IPAddress& ip, char* out, size_t n) {
    snprintf(out, n, "%u.%u.%u.%u", (unsigned)ip[0], (unsigned)ip[1], (unsigned)ip[2], (unsigned)ip[3]);
}

// SSID baglanti kurulunca bir kez okunur (her ekran cizimde String olusturulmaz)
void refreshNetInfo() {
    String ssid = WiFi.SSID();
    sanitizeAscii(ssid.c_str(), g_ssidBuf, sizeof(g_ssidBuf));
}

void drawThickLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color, bool thin) {
    g_display.drawLine(x0, y0, x1, y1, color);
    g_display.drawLine(x0 + 1, y0, x1 + 1, y1, color);
    if (!thin) {
        g_display.drawLine(x0 - 1, y0, x1 - 1, y1, color);
        g_display.drawLine(x0, y0 + 1, x1, y1 + 1, color);
    }
}

// Dolu daire + beyaz onay (tik) isareti
void drawIconCheck(int16_t cx, int16_t cy, int16_t r, uint16_t fill) {
    g_display.fillCircle(cx, cy, r, fill);
    int16_t a = r / 2;
    bool thin = r < 10;
    drawThickLine(cx - a, cy, cx - a / 4, cy + (a * 4) / 5, CZ_WHITE, thin);
    drawThickLine(cx - a / 4, cy + (a * 4) / 5, cx + a, cy - (a * 3) / 5, CZ_WHITE, thin);
}

// Dolu daire + beyaz capraz (hata) isareti
void drawIconCross(int16_t cx, int16_t cy, int16_t r, uint16_t fill) {
    g_display.fillCircle(cx, cy, r, fill);
    int16_t a = (r * 2) / 5 + 1;
    bool thin = r < 10;
    drawThickLine(cx - a, cy - a, cx + a, cy + a, CZ_WHITE, thin);
    drawThickLine(cx - a, cy + a, cx + a, cy - a, CZ_WHITE, thin);
}

// Bekleme: halka + merkez nokta
void drawIconWait(int16_t cx, int16_t cy, int16_t r, uint16_t color) {
    g_display.drawCircle(cx, cy, r, color);
    g_display.drawCircle(cx, cy, r - 1, color);
    g_display.fillCircle(cx, cy, r / 3, color);
}

// ---------------------------------------------------------------------------
// GFX font yardimcilari (fontlar taban cizgisine gore yazar; olcum getTextBounds ile)
// ---------------------------------------------------------------------------
int16_t fontTextWidth(const GFXfont* f, const char* str) {
    int16_t x1, y1;
    uint16_t w, h;
    g_display.setFont(f);
    g_display.setTextSize(1);
    g_display.getTextBounds(str, 0, 0, &x1, &y1, &w, &h);
    g_display.setFont(NULL);
    return (int16_t)w;
}

// Metnin murekkep baslangici x olacak sekilde, taban cizgisi baseY'de yazar; genisligi dondurur
int16_t drawFontText(const GFXfont* f, const char* str, int16_t x, int16_t baseY, uint16_t color) {
    int16_t x1, y1;
    uint16_t w, h;
    g_display.setFont(f);
    g_display.setTextSize(1);
    g_display.getTextBounds(str, 0, 0, &x1, &y1, &w, &h);
    g_display.setCursor(x - x1, baseY);
    g_display.setTextColor(color);
    g_display.print(str);
    g_display.setFont(NULL);
    return (int16_t)w;
}

// Metni sigan en buyuk fontla yazar: 12pt -> 9pt -> varsayilan piksel font (gerekirse kisaltir).
// baseY = taban cizgisi, maxW = kullanilabilir genislik (piksel)
void drawFittedText(const char* str, int16_t x, int16_t baseY, int16_t maxW, uint16_t color) {
    const GFXfont* fonts[2] = { &FreeSansBold12pt7b, &FreeSansBold9pt7b };
    for (int i = 0; i < 2; i++) {
        if (fontTextWidth(fonts[i], str) <= maxW) {
            drawFontText(fonts[i], str, x, baseY, color);
            return;
        }
    }
    char tmp[34];
    snprintf(tmp, sizeof(tmp), "%s", str);
    size_t maxChars = (size_t)(maxW / 6);
    if (maxChars < sizeof(tmp) && strlen(tmp) > maxChars) {
        tmp[maxChars] = '\0';
        if (maxChars >= 2) { tmp[maxChars - 1] = '.'; tmp[maxChars - 2] = '.'; }
    }
    g_display.setFont(NULL);
    g_display.setTextSize(1);
    g_display.setTextColor(color);
    g_display.setCursor(x, baseY - 7);
    g_display.print(tmp);
}

// Termometre ikonu (genislik ~9, yukseklik ~19; cy = ikonun orta noktasi)
void drawThermoIcon(int16_t cx, int16_t cy, uint16_t color) {
    g_display.drawRoundRect(cx - 3, cy - 9, 6, 12, 3, color);
    g_display.fillRect(cx - 1, cy - 6, 2, 9, color);
    g_display.fillCircle(cx, cy + 5, 4, color);
}

// Damla ikonu (genislik ~9, yukseklik ~14; cy = ikonun orta noktasi)
void drawDropIcon(int16_t cx, int16_t cy, uint16_t color) {
    g_display.fillTriangle(cx, cy - 7, cx - 4, cy + 1, cx + 4, cy + 1, color);
    g_display.fillCircle(cx, cy + 2, 4, color);
}

// ---------------------------------------------------------------------------
// Termostat kadrani: dis halka = sicaklik, ic ince halka = nem (270 derece, yuvarlak uclu)
// Sadece degisen kisimlar cizilir (titreme yok).
// ---------------------------------------------------------------------------
constexpr int16_t DIAL_CX    = 120;
constexpr int16_t DIAL_CY    = 130;
constexpr int16_t DIAL_TEMP_R        = 96;    // sicaklik halkasi (orta cizgi yaricapi)
constexpr int16_t DIAL_TEMP_TH       = 10;
constexpr int16_t DIAL_HUM_R        = 78;    // nem halkasi
constexpr int16_t DIAL_HUM_TH       = 6;
constexpr int16_t DIAL_RING_STEPS = 180;   // 270 derece / 1.5 derece

struct RingCache {
    int16_t steps;
    bool    lost;
};
RingCache g_ring[2];
char    g_dialT[10] = "";
char    g_dialH[12] = "";
int16_t g_dialLost    = -1;
int16_t g_dialRowKey  = -1;
int16_t g_dialRowHist = -1;

// 270 derecelik halkanin idx'inci (1.5 derecelik) segmenti; merkez (cx, cy)
void ringSegAt(int16_t cx, int16_t cy, int16_t r, int16_t th, int16_t idx, uint16_t color) {
    const float a0 = radians(135.0f + idx * 1.5f);
    const float a1 = radians(135.0f + idx * 1.5f + 2.0f);   // 0.5 derece binme: catlak kalmasin
    const float c0 = cosf(a0), s0 = sinf(a0), c1 = cosf(a1), s1 = sinf(a1);
    const float ro = r + th * 0.5f, ri = r - th * 0.5f;
    const int16_t xo0 = cx + (int16_t)lroundf(ro * c0), yo0 = cy + (int16_t)lroundf(ro * s0);
    const int16_t xo1 = cx + (int16_t)lroundf(ro * c1), yo1 = cy + (int16_t)lroundf(ro * s1);
    const int16_t xi0 = cx + (int16_t)lroundf(ri * c0), yi0 = cy + (int16_t)lroundf(ri * s0);
    const int16_t xi1 = cx + (int16_t)lroundf(ri * c1), yi1 = cy + (int16_t)lroundf(ri * s1);
    g_display.fillTriangle(xo0, yo0, xo1, yo1, xi0, yi0, color);
    g_display.fillTriangle(xo1, yo1, xi1, yi1, xi0, yi0, color);
}

// idx konumunda, halka orta cizgisi uzerinde dolu daire (yuvarlak uc / beyaz nokta / silme)
void ringCapAt(int16_t cx, int16_t cy, int16_t r, int16_t idx, int16_t rad, uint16_t color) {
    const float a = radians(135.0f + idx * 1.5f);
    g_display.fillCircle(cx + (int16_t)lroundf(r * cosf(a)), cy + (int16_t)lroundf(r * sinf(a)), rad, color);
}

// Genel halka guncelleyici (kadran ve acilis ekrani ortak kullanir). pct 0..1.
// Sadece degisen segmentler cizilir. Onbellek (cSteps/cLost) cagiran tarafta tutulur; cSteps<0 = ilk cizim.
void updateRingAt(int16_t& cSteps, bool& cLost, int16_t cx, int16_t cy, int16_t r, int16_t th,
                  float pct, uint16_t color, bool lost, bool knob) {
    int16_t steps = 0;
    if (!lost && !isnan(pct)) {
        if (pct < 0.0f) pct = 0.0f;
        if (pct > 1.0f) pct = 1.0f;
        steps = (int16_t)(pct * DIAL_RING_STEPS + 0.5f);
    }

    int16_t from, to;
    if (cSteps < 0 || cLost != lost) {               // ilk cizim veya durum degisti: tum halka
        from = 0;
        to = DIAL_RING_STEPS;
    } else if (steps == cSteps) {
        return;                                      // degismedi
    } else {                                         // sadece degisen aralik (+/-4 segment)
        from = (steps < cSteps ? steps : cSteps) - 4;
        to   = (steps > cSteps ? steps : cSteps) + 4;
        if (from < 0) from = 0;
        if (to > DIAL_RING_STEPS) to = DIAL_RING_STEPS;
    }

    // Eski deger ucundaki yuvarlak uc ve beyaz nokta halka bandinin 1-2 piksel disina tasar;
    // sadece segmentleri yeniden boyamak bu pikselleri silmez ("piksel izi"). Once arka planla sil.
    if (cSteps > 0 && cSteps < DIAL_RING_STEPS) {
        ringCapAt(cx, cy, r, cSteps, th / 2 + 2, CZ_BLACK);
    }

    for (int16_t i = from; i < to; i++) {
        ringSegAt(cx, cy, r, th, i, i < steps ? color : CZ_TRACK);
    }
    ringCapAt(cx, cy, r, 0, th / 2, steps > 0 ? color : CZ_TRACK);                       // baslangic ucu
    ringCapAt(cx, cy, r, DIAL_RING_STEPS, th / 2, steps >= DIAL_RING_STEPS ? color : CZ_TRACK);   // bitis ucu
    if (steps > 0 && steps < DIAL_RING_STEPS) ringCapAt(cx, cy, r, steps, th / 2, color);        // deger ucu
    if (knob && steps > 0) ringCapAt(cx, cy, r, steps, 2, CZ_WHITE);                             // beyaz nokta
    cSteps = steps;
    cLost  = lost;
}

// Termostat kadrani icin ince sarmalayici (merkez: DIAL_CX, DIAL_CY)
void updateDialRing(uint8_t gi, int16_t r, int16_t th, float pct, uint16_t color, bool lost, bool knob) {
    updateRingAt(g_ring[gi].steps, g_ring[gi].lost, DIAL_CX, DIAL_CY, r, th, pct, color, lost, knob);
}

// Ortadaki buyuk sicaklik degeri (birim yok: termometre ikonu ve renk yeterli)
void drawDialTemp(const char* str, uint16_t color) {
    g_display.fillRect(58, 98, 124, 44, CZ_BLACK);
    const GFXfont* f = &FreeSansBold24pt7b;
    int16_t w = fontTextWidth(f, str);
    if (w > 120) {                                   // cok uzunsa kucuk font
        f = &FreeSansBold18pt7b;
        w = fontTextWidth(f, str);
    }
    drawFontText(f, str, DIAL_CX - w / 2, 136, color);
}

// Nem satiri: damla ikonu + buyuk deger + kucuk "%"
void drawDialHum(const char* str, uint16_t color, bool lost) {
    g_display.fillRect(63, 149, 114, 29, CZ_BLACK);
    const int16_t iconW = 9, gapI = 6, gapP = 3;
    const GFXfont* f = &FreeSansBold18pt7b;
    int16_t wNum = fontTextWidth(f, str);
    int16_t wPct = fontTextWidth(&FreeSansBold12pt7b, "%");
    int16_t total = iconW + gapI + wNum + gapP + wPct;
    if (total > 112) {                               // sigmazsa bir kucuk font
        f = &FreeSansBold12pt7b;
        wNum = fontTextWidth(f, str);
        total = iconW + gapI + wNum + gapP + wPct;
    }
    int16_t x = DIAL_CX - total / 2;
    drawDropIcon(x + iconW / 2, 164, lost ? CZ_GRAY : CZ_TEAL);
    int16_t nx = x + iconW + gapI;
    drawFontText(f, str, nx, 176, color);
    drawFontText(&FreeSansBold12pt7b, "%", nx + wNum + gapP, 176, color);
}

// Alt satir: sensor durumu (ikon + yazi) ve kayit sayisi
void drawDialStatusRow(bool force) {
    int16_t key  = !g_sensorConnected ? 0 : (g_isStabilized ? 2 : 1);
    int16_t hist = (int16_t)g_historyCount;
    if (!force && key == g_dialRowKey && hist == g_dialRowHist) return;
    g_dialRowKey  = key;
    g_dialRowHist = hist;

    g_display.fillRect(0, 216, 240, 24, CZ_BLACK);
    g_display.setTextSize(2);
    g_display.setCursor(32, 220);
    if (key == 0) {
        drawIconCross(18, 228, 8, CZ_RED);
        g_display.setTextColor(CZ_RED);
        g_display.print("HATA");
    } else if (key == 2) {
        drawIconCheck(18, 228, 8, CZ_EMERALD);
        g_display.setTextColor(CZ_EMERALD);
        g_display.print("STABIL");
    } else {
        drawIconWait(18, 228, 8, CZ_ORANGE);
        g_display.setTextColor(CZ_ORANGE);
        g_display.print("BEKLE");
    }
    char cnt[12];
    snprintf(cnt, sizeof(cnt), "%d/%d", (int)g_historyCount, (int)MAX_HISTORY);
    g_display.setTextSize(1);
    g_display.setTextColor(CZ_GRAY);
    g_display.setCursor(222 - (int16_t)strlen(cnt) * 6, 224);
    g_display.print(cnt);
}

// ---------------------------------------------------------------------------
// ACILIS EKRANI: ic ice uc dairesel gosterge (dis=mercan, orta=turkuaz, ic=zumrut).
// Acilis adimlarina (ekran, sensor, WiFi, hazir) gore halkalar dolar; altta durum yazisi gorunur.
// ---------------------------------------------------------------------------
constexpr int16_t  SPL_CX       = 120;
constexpr int16_t  SPL_CY       = 114;
constexpr int16_t  SPL_R[3]     = {96, 82, 69};
constexpr int16_t  SPL_TH[3]    = {10, 8, 6};
const     uint16_t SPL_COLOR[3] = {CZ_CORAL, CZ_TEAL, CZ_EMERALD};
RingCache g_splRing[3];
float     g_splPct[3] = {0.0f, 0.0f, 0.0f};

// Alt durum satiri
void splashStatus(const char* msg, uint16_t color) {
    g_display.fillRect(0, 222, 240, 16, CZ_BLACK);
    drawCenteredText(msg, 226, color, 1);
}

// Halkalari verilen hedef seviyelere (0..1) yumusakca doldurur/bosaltir, sonra durum yazisini gunceller
void splashProgress(float outer, float mid, float inner, const char* msg, uint16_t color) {
    const float target[3] = {outer, mid, inner};
    const float stepPct = 2.0f / DIAL_RING_STEPS;      // kare basina 2 segment
    bool moving = true;
    while (moving) {
        moving = false;
        for (int i = 0; i < 3; i++) {
            float d = target[i] - g_splPct[i];
            if (d > stepPct)       { g_splPct[i] += stepPct; moving = true; }
            else if (d < -stepPct) { g_splPct[i] -= stepPct; moving = true; }
            else                   { g_splPct[i] = target[i]; }
            updateRingAt(g_splRing[i].steps, g_splRing[i].lost, SPL_CX, SPL_CY,
                         SPL_R[i], SPL_TH[i], g_splPct[i], SPL_COLOR[i], false, i < 2);
        }
        delay(6);
    }
    splashStatus(msg, color);
}

// Acilis ekraninin sabit kismi (halka izleri, marka yazisi, surum)
void drawSplashScreen() {
    g_display.fillScreen(CZ_BLACK);
    for (int i = 0; i < 3; i++) {
        g_splRing[i].steps = -1;
        g_splRing[i].lost = false;
        g_splPct[i] = 0.0f;
        updateRingAt(g_splRing[i].steps, g_splRing[i].lost, SPL_CX, SPL_CY,
                     SPL_R[i], SPL_TH[i], 0.0f, SPL_COLOR[i], false, i < 2);
    }

    // Merkez: marka
    const GFXfont* f = &FreeSansBold18pt7b;
    int16_t w = fontTextWidth(f, "CAKIR");
    if (w > 104) {
        f = &FreeSansBold12pt7b;
        w = fontTextWidth(f, "CAKIR");
    }
    drawFontText(f, "CAKIR", SPL_CX - w / 2, 120, CZ_WHITE);
    int16_t w2 = fontTextWidth(&FreeSansBold12pt7b, "PRO");
    drawFontText(&FreeSansBold12pt7b, "PRO", SPL_CX - w2 / 2, 146, CZ_CORAL);

    // Halkalarin altinda: urun adi, surum, durum
    drawCenteredText("REFERANS CIHAZI", 196, CZ_GRAY, 1);
    drawCenteredText(FW_PRODUCT, 210, CZ_ICE_BLUE, 1);
    splashStatus("Baslatiliyor...", CZ_GRAY);
}

// Ana ekran kartlari: ikon + buyuk deger + birim; altinda Min/Maks (gercek gecmis kayitlarindan)
constexpr int16_t MAIN_CARD_X  = 10;
constexpr int16_t MAIN_CARD_W  = 220;
constexpr int16_t MAIN_CARD_H  = 90;
constexpr int16_t MAIN_CARD_Y1 = 28;    // sicaklik karti
constexpr int16_t MAIN_CARD_Y2 = 124;   // nem karti

void drawMainCard(int16_t top, bool isTemp, const char* val, const char* mn, const char* mx, bool lost, bool valid) {
    const uint16_t accent = isTemp ? CZ_CORAL : CZ_TEAL;
    const uint16_t valCol = lost ? CZ_RED : (valid ? accent : CZ_GRAY);

    // Kart ici temizlenir, cerceve korunur
    g_display.fillRect(MAIN_CARD_X + 4, top + 4, MAIN_CARD_W - 8, MAIN_CARD_H - 8, CZ_DARK_NAVY);
    g_display.drawFastHLine(MAIN_CARD_X + 14, top + 56, MAIN_CARD_W - 28, CZ_DARK_GRAY);   // ayirici cizgi

    // --- Ikon + buyuk deger + birim (grup ortalanir) ---
    const GFXfont* vf = &FreeSansBold24pt7b;
    const GFXfont* uf = &FreeSansBold12pt7b;
    const int16_t iconW = 9, gapI = 12, gapU = 6;
    int16_t wv = fontTextWidth(vf, val);
    int16_t wu = isTemp ? (9 + fontTextWidth(uf, "C")) : fontTextWidth(uf, "%");   // sicaklik: derece halkasi + C
    int16_t total = iconW + gapI + wv + gapU + wu;
    if (total > 196) {                                  // cok genis ise bir kucuk font
        vf = &FreeSansBold18pt7b;
        wv = fontTextWidth(vf, val);
        total = iconW + gapI + wv + gapU + wu;
    }
    const int16_t base = top + 43;
    int16_t x = MAIN_CARD_X + (MAIN_CARD_W - total) / 2;
    if (isTemp) drawThermoIcon(x + 4, base - 17, lost ? CZ_GRAY : accent);
    else        drawDropIcon(x + 4, base - 17, lost ? CZ_GRAY : accent);
    int16_t vx = x + iconW + gapI;
    drawFontText(vf, val, vx, base, valCol);
    int16_t ux = vx + wv + gapU;
    if (isTemp) {                                       // ust seviyede kucuk birim: ° C
        g_display.drawCircle(ux + 3, base - 30, 3, valCol);
        g_display.drawCircle(ux + 3, base - 30, 2, valCol);
        drawFontText(uf, "C", ux + 9, base - 17, valCol);
    } else {
        drawFontText(uf, "%", ux, base - 17, valCol);
    }

    // --- Min / Maks satiri ---
    const GFXfont* mf = &FreeSansBold9pt7b;
    const int16_t mb = top + 79;
    int16_t wMinL = fontTextWidth(mf, "Min");
    drawFontText(mf, "Min", MAIN_CARD_X + 16, mb, CZ_GRAY);
    drawFontText(mf, mn, MAIN_CARD_X + 16 + wMinL + 6, mb, lost ? CZ_GRAY : CZ_ICE_BLUE);

    int16_t wMaxL = fontTextWidth(mf, "Max");
    int16_t wMaxV = fontTextWidth(mf, mx);
    int16_t xr = MAIN_CARD_X + MAIN_CARD_W - 16 - (wMaxL + 6 + wMaxV);
    drawFontText(mf, "Max", xr, mb, CZ_GRAY);
    drawFontText(mf, mx, xr + wMaxL + 6, mb, lost ? CZ_GRAY : CZ_ORANGE);
}

// Alt serit: normalde marka + surum, sensor hatasinda kirmizi uyari
void drawMainFooter(bool lost) {
    g_display.fillRect(0, 225, 240, 15, CZ_DARK_NAVY);
    g_display.setTextSize(1);
    if (lost) {
        g_display.setTextColor(CZ_RED);
        g_display.setCursor(24, 228);
        g_display.print("! SENSOR BAGLANTI HATASI");
    } else {
        g_display.setTextColor(CZ_DARK_GRAY);
        g_display.setCursor(8, 228);
        g_display.print("CAKIR PRO ELITE");
        g_display.setCursor(154, 228);   // 13 karakter x 6 px = 78 px -> sag kenara hizali
        g_display.print(FW_PRODUCT);
    }
}

void drawMainDigital(bool fullRedraw) {
    // Her kart kendi durumunu hatirlar; sadece degisen kart yeniden cizilir (titreme yok)
    static char    cT[10] = "", cTn[10] = "", cTx[10] = "";
    static char    cH[12] = "", cHn[10] = "", cHx[10] = "";
    static int16_t cLost = -1;

    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        g_display.fillRoundRect(MAIN_CARD_X, MAIN_CARD_Y1, MAIN_CARD_W, MAIN_CARD_H, 12, CZ_DARK_NAVY);
        g_display.drawRoundRect(MAIN_CARD_X, MAIN_CARD_Y1, MAIN_CARD_W, MAIN_CARD_H, 12, CZ_DARK_GRAY);
        g_display.fillRoundRect(MAIN_CARD_X, MAIN_CARD_Y2, MAIN_CARD_W, MAIN_CARD_H, 12, CZ_DARK_NAVY);
        g_display.drawRoundRect(MAIN_CARD_X, MAIN_CARD_Y2, MAIN_CARD_W, MAIN_CARD_H, 12, CZ_DARK_GRAY);
        cT[0] = cTn[0] = cTx[0] = cH[0] = cHn[0] = cHx[0] = '\0';
        cLost = -1;
    }

    drawStatusBar(fullRedraw);

    bool lost = !g_sensorConnected;
    bool tValid = !isnan(g_calibratedTemp);
    bool hValid = !isnan(g_calibratedHum);
    HistStats hs = getHistStats();

    char ts[10], tn[10], tx[10], hn[12], hmn[10], hmx[10];
    if (tValid) snprintf(ts, sizeof(ts), "%.1f", g_calibratedTemp); else snprintf(ts, sizeof(ts), "--.-");
    if (hValid) {
        if (g_calibratedHum >= 99.95f) snprintf(hn, sizeof(hn), "100");
        else snprintf(hn, sizeof(hn), "%.1f", g_calibratedHum);
    } else {
        snprintf(hn, sizeof(hn), "--.-");
    }
    if (hs.valid) {
        snprintf(tn, sizeof(tn), "%.1f", hs.tMin);  snprintf(tx, sizeof(tx), "%.1f", hs.tMax);
        snprintf(hmn, sizeof(hmn), "%.1f", hs.hMin); snprintf(hmx, sizeof(hmx), "%.1f", hs.hMax);
    } else {
        snprintf(tn, sizeof(tn), "--.-");  snprintf(tx, sizeof(tx), "--.-");
        snprintf(hmn, sizeof(hmn), "--.-"); snprintf(hmx, sizeof(hmx), "--.-");
    }

    bool lostChanged = (cLost != (lost ? 1 : 0));
    if (strcmp(ts, cT) != 0 || strcmp(tn, cTn) != 0 || strcmp(tx, cTx) != 0 || lostChanged) {
        snprintf(cT, sizeof(cT), "%s", ts);
        snprintf(cTn, sizeof(cTn), "%s", tn);
        snprintf(cTx, sizeof(cTx), "%s", tx);
        drawMainCard(MAIN_CARD_Y1, true, ts, tn, tx, lost, tValid);
    }
    if (strcmp(hn, cH) != 0 || strcmp(hmn, cHn) != 0 || strcmp(hmx, cHx) != 0 || lostChanged) {
        snprintf(cH, sizeof(cH), "%s", hn);
        snprintf(cHn, sizeof(cHn), "%s", hmn);
        snprintf(cHx, sizeof(cHx), "%s", hmx);
        drawMainCard(MAIN_CARD_Y2, false, hn, hmn, hmx, lost, hValid);
    }
    if (fullRedraw || lostChanged) {
        drawMainFooter(lost);
    }
    cLost = lost ? 1 : 0;
}

void drawDualGauge(bool fullRedraw) {
    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        g_ring[0].steps = -1;
        g_ring[1].steps = -1;
        g_ring[0].lost = g_ring[1].lost = false;
        g_dialT[0] = '\0';
        g_dialH[0] = '\0';
        g_dialLost = -1;
        g_dialRowKey = -1;

        // Sicaklik halkasinin uc noktalari altinda olcek etiketleri
        g_display.setTextSize(1);
        g_display.setTextColor(CZ_GRAY);
        g_display.setCursor(DIAL_CX - 68 - 9, 206);
        g_display.print("-10");
        g_display.setCursor(DIAL_CX + 68 - 6, 206);
        g_display.print("60");
    }

    drawStatusBar(fullRedraw);
    bool lost = !g_sensorConnected;

    float tp = isnan(g_calibratedTemp) ? 0.0f : (g_calibratedTemp + 10.0f) / 70.0f;   // -10..60 C
    float hp = isnan(g_calibratedHum)  ? 0.0f : g_calibratedHum / 100.0f;              // 0..100 %
    updateDialRing(0, DIAL_TEMP_R, DIAL_TEMP_TH, tp, CZ_CORAL, lost, true);
    updateDialRing(1, DIAL_HUM_R, DIAL_HUM_TH, hp, CZ_TEAL, lost, false);

    // Termometre ikonu (sensor durumu degisince renk degisir; degerler yeniden cizilsin)
    if (g_dialLost != (lost ? 1 : 0)) {
        g_dialLost = lost ? 1 : 0;
        g_dialT[0] = '\0';
        g_dialH[0] = '\0';
        g_display.fillRect(DIAL_CX - 8, 70, 16, 24, CZ_BLACK);
        drawThermoIcon(DIAL_CX, 82, lost ? CZ_GRAY : CZ_CORAL);
    }

    // Sicaklik degeri
    char ts[10];
    bool tValid = !isnan(g_calibratedTemp);
    if (tValid) snprintf(ts, sizeof(ts), "%.1f", g_calibratedTemp);
    else snprintf(ts, sizeof(ts), "--.-");
    if (strcmp(ts, g_dialT) != 0) {
        snprintf(g_dialT, sizeof(g_dialT), "%s", ts);
        drawDialTemp(ts, lost ? CZ_RED : (tValid ? CZ_CORAL : CZ_GRAY));
    }

    // Nem degeri
    char hn[12];
    bool hValid = !isnan(g_calibratedHum);
    if (hValid) {
        if (g_calibratedHum >= 99.95f) snprintf(hn, sizeof(hn), "100");
        else snprintf(hn, sizeof(hn), "%.1f", g_calibratedHum);
    } else {
        snprintf(hn, sizeof(hn), "--.-");
    }
    if (strcmp(hn, g_dialH) != 0) {
        snprintf(g_dialH, sizeof(g_dialH), "%s", hn);
        drawDialHum(hn, lost ? CZ_RED : (hValid ? CZ_TEAL : CZ_GRAY), lost);
    }

    drawDialStatusRow(fullRedraw);
}

// Alt kartlar: ANLIK sicaklik ve nem (ortalama degil)
constexpr int16_t GRAPH_CARD_Y  = 170;
constexpr int16_t GRAPH_CARD_H  = 60;
constexpr int16_t GRAPH_CARD_W  = 114;
constexpr int16_t GRAPH_CARD_XL = 4;
constexpr int16_t GRAPH_CARD_XR = 122;

void drawGraphCards(const char* ts, const char* hn, bool lost) {
    const int16_t iconW = 9, gapI = 6, gapP = 3;
    const GFXfont* big = &FreeSansBold18pt7b;
    const GFXfont* pctFont = &FreeSansBold9pt7b;
    int16_t wT = fontTextWidth(big, ts);
    int16_t wH = fontTextWidth(big, hn);
    int16_t wP = fontTextWidth(pctFont, "%");
    int16_t digitH = 26;
    // Iki kart ayni boyutta olsun: biri sigmazsa ikisi de kucuk fontla
    if ((iconW + gapI + wT) > (GRAPH_CARD_W - 10) || (iconW + gapI + wH + gapP + wP) > (GRAPH_CARD_W - 10)) {
        big = &FreeSansBold12pt7b;
        wT = fontTextWidth(big, ts);
        wH = fontTextWidth(big, hn);
        digitH = 17;
    }
    const int16_t base = GRAPH_CARD_Y + 49;
    const int16_t iconY = base - digitH / 2;

    // --- Sicaklik karti ---
    g_display.fillRect(GRAPH_CARD_XL + 4, GRAPH_CARD_Y + 16, GRAPH_CARD_W - 8, GRAPH_CARD_H - 20, CZ_DARK_NAVY);
    {
        int16_t total = iconW + gapI + wT;
        int16_t x = GRAPH_CARD_XL + (GRAPH_CARD_W - total) / 2;
        drawThermoIcon(x + iconW / 2, iconY, lost ? CZ_GRAY : CZ_CORAL);
        drawFontText(big, ts, x + iconW + gapI, base, lost ? CZ_RED : CZ_CORAL);
    }
    // --- Nem karti ---
    g_display.fillRect(GRAPH_CARD_XR + 4, GRAPH_CARD_Y + 16, GRAPH_CARD_W - 8, GRAPH_CARD_H - 20, CZ_DARK_NAVY);
    {
        int16_t total = iconW + gapI + wH + gapP + wP;
        int16_t x = GRAPH_CARD_XR + (GRAPH_CARD_W - total) / 2;
        drawDropIcon(x + iconW / 2, iconY, lost ? CZ_GRAY : CZ_TEAL);
        int16_t nx = x + iconW + gapI;
        drawFontText(big, hn, nx, base, lost ? CZ_RED : CZ_TEAL);
        drawFontText(pctFont, "%", nx + wH + gapP, base, lost ? CZ_RED : CZ_TEAL);
    }
}

void drawGraphScreen(bool fullRedraw) {
    static uint32_t cSeq = 0;
    static char     cT[10] = "", cH[12] = "";
    static int16_t  cLost = -1;

    const int16_t PX = 10, PY = 46, PW = 220, PH = 112;   // grafik kutusu

    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        g_display.setTextSize(1);
        g_display.setTextColor(CZ_WHITE);
        g_display.setCursor(10, 33);
        char title[24];
        unsigned long windowMin = ((unsigned long)MAX_HISTORY * g_intervals.historyLogMs) / 60000UL;
        snprintf(title, sizeof(title), "SON %lu DK", windowMin);
        g_display.print(title);

        // Lejant (renkli noktalar)
        g_display.fillCircle(104, 37, 3, CZ_CORAL);
        g_display.setTextColor(CZ_GRAY);
        g_display.setCursor(111, 33);
        g_display.print("Sicaklik");
        g_display.fillCircle(176, 37, 3, CZ_TEAL);
        g_display.setCursor(183, 33);
        g_display.print("Nem");

        // Alt kartlarin statik cercevesi
        g_display.fillRoundRect(GRAPH_CARD_XL, GRAPH_CARD_Y, GRAPH_CARD_W, GRAPH_CARD_H, 10, CZ_DARK_NAVY);
        g_display.drawRoundRect(GRAPH_CARD_XL, GRAPH_CARD_Y, GRAPH_CARD_W, GRAPH_CARD_H, 10, CZ_DARK_GRAY);
        g_display.fillRoundRect(GRAPH_CARD_XR, GRAPH_CARD_Y, GRAPH_CARD_W, GRAPH_CARD_H, 10, CZ_DARK_NAVY);
        g_display.drawRoundRect(GRAPH_CARD_XR, GRAPH_CARD_Y, GRAPH_CARD_W, GRAPH_CARD_H, 10, CZ_DARK_GRAY);
        g_display.setTextColor(CZ_GRAY);
        g_display.setCursor(GRAPH_CARD_XL + 12, GRAPH_CARD_Y + 7);
        g_display.print("ANLIK");
        g_display.setCursor(GRAPH_CARD_XR + 12, GRAPH_CARD_Y + 7);
        g_display.print("ANLIK");

        cSeq  = g_historySeq + 1;   // grafigi zorla ciz
        cT[0] = '\0';
        cH[0] = '\0';
        cLost = -1;
    }

    drawStatusBar(fullRedraw);

    // --- GRAFIK: sadece yeni gecmis kaydi geldiginde yeniden cizilir ---
    if (cSeq != g_historySeq) {
        cSeq = g_historySeq;
        g_display.fillRoundRect(PX, PY, PW, PH, 8, CZ_DARK_NAVY);
        g_display.drawRoundRect(PX, PY, PW, PH, 8, CZ_DARK_GRAY);
        for (int16_t k = 1; k <= 3; k++) {   // soluk yatay kilavuz cizgileri
            int16_t gy = PY + (PH * k) / 4;
            for (int16_t gx = PX + 10; gx < PX + PW - 10; gx += 6) {
                g_display.drawFastHLine(gx, gy, 2, CZ_TRACK);
            }
        }

        if (g_historyCount >= 2) {
            HistStats hs = getHistStats();
            float minT = hs.tMin, maxT = hs.tMax;
            if (maxT - minT < 1.0f) { maxT += 0.5f; minT -= 0.5f; }
            float minH = hs.hMin, maxH = hs.hMax;
            if (maxH - minH < 1.0f) { maxH += 1.0f; minH -= 1.0f; }

            const int16_t ix0 = PX + 24, ix1 = PX + PW - 24;   // etiketler icin kenar boslugu
            const int16_t iy0 = PY + 12, iy1 = PY + PH - 12;
            const int16_t iw = ix1 - ix0, ih = iy1 - iy0;

            int16_t px = 0, pty = 0, phy = 0;
            for (size_t i = 0; i < g_historyCount; i++) {
                const HistoryRecord& rec = histAt(i);
                int16_t x  = ix0 + (int16_t)((i * (size_t)iw) / (g_historyCount - 1));
                int16_t ty = iy1 - (int16_t)(((rec.temperature - minT) / (maxT - minT)) * ih);
                int16_t hy = iy1 - (int16_t)(((rec.humidity - minH) / (maxH - minH)) * ih);
                if (i > 0) {   // 2 piksel kalinlik
                    g_display.drawLine(px, pty, x, ty, CZ_CORAL);
                    g_display.drawLine(px, pty + 1, x, ty + 1, CZ_CORAL);
                    g_display.drawLine(px, phy, x, hy, CZ_TEAL);
                    g_display.drawLine(px, phy + 1, x, hy + 1, CZ_TEAL);
                }
                px = x; pty = ty; phy = hy;
            }
            // Son nokta isaretleri
            g_display.fillCircle(px, pty, 3, CZ_CORAL);
            g_display.fillCircle(px, phy, 3, CZ_TEAL);

            // Eksen etiketleri: sol sicaklik (mercan), sag nem (turkuaz)
            char lbl[8];
            g_display.setTextSize(1);
            g_display.setTextColor(CZ_CORAL);
            snprintf(lbl, sizeof(lbl), "%.0f", maxT);
            g_display.setCursor(PX + 6, PY + 5);
            g_display.print(lbl);
            snprintf(lbl, sizeof(lbl), "%.0f", minT);
            g_display.setCursor(PX + 6, PY + PH - 13);
            g_display.print(lbl);
            g_display.setTextColor(CZ_TEAL);
            snprintf(lbl, sizeof(lbl), "%.0f", maxH);
            g_display.setCursor(PX + PW - 6 - (int16_t)strlen(lbl) * 6, PY + 5);
            g_display.print(lbl);
            snprintf(lbl, sizeof(lbl), "%.0f", minH);
            g_display.setCursor(PX + PW - 6 - (int16_t)strlen(lbl) * 6, PY + PH - 13);
            g_display.print(lbl);
        } else {
            drawCenteredText("Yetersiz veri", 96, CZ_GRAY, 1);
        }
    }

    // --- ALT KARTLAR: anlik olcum (degisince yeniden cizilir) ---
    bool lost = !g_sensorConnected;
    char ts[10], hn[12];
    if (!isnan(g_calibratedTemp)) snprintf(ts, sizeof(ts), "%.1f", g_calibratedTemp);
    else snprintf(ts, sizeof(ts), "--.-");
    if (!isnan(g_calibratedHum)) {
        if (g_calibratedHum >= 99.95f) snprintf(hn, sizeof(hn), "100");
        else snprintf(hn, sizeof(hn), "%.1f", g_calibratedHum);
    } else {
        snprintf(hn, sizeof(hn), "--.-");
    }
    if (fullRedraw || strcmp(ts, cT) != 0 || strcmp(hn, cH) != 0 || cLost != (lost ? 1 : 0)) {
        snprintf(cT, sizeof(cT), "%s", ts);
        snprintf(cH, sizeof(cH), "%s", hn);
        cLost = lost ? 1 : 0;
        drawGraphCards(ts, hn, lost);
    }
}

void drawStatusScreen(bool fullRedraw) {
    // Her kutu kendi durumunu hatirlar; sadece degisen kutu yeniden cizilir (titreme yok)
    static char    cSsid[34] = "", cIp[20] = "";
    static int16_t cMode = -1, cBars = -1, cRssi = 0, cSensor = -1, cHist = -1;

    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        g_display.setTextSize(1);
        g_display.setTextColor(CZ_WHITE);
        g_display.setCursor(10, 32);
        g_display.print("SISTEM DURUMU");
        g_display.fillRect(0, 225, 240, 15, CZ_DARK_NAVY);
        g_display.setTextColor(CZ_DARK_GRAY);
        g_display.setCursor(8, 228);
        g_display.print("myfavoritess@gmail.com");
        cMode = -1; cSensor = -1; cHist = -1;
    }

    drawStatusBar(fullRedraw);

    // --- WiFi KUTUSU: ag adi (SSID) + IP + sinyal ---
    int16_t mode;
    char ssid[34];
    char ip[20];
    int rssi = 0;
    if (WiFi.status() == WL_CONNECTED) {
        mode = 1;
        if (g_ssidBuf[0] == '\0') refreshNetInfo();
        snprintf(ssid, sizeof(ssid), "%s", g_ssidBuf);
        ipToStr(WiFi.localIP(), ip, sizeof(ip));
        rssi = g_rssi;
    } else if (g_currentState == SystemState::AP_MODE) {
        mode = 2;
        snprintf(ssid, sizeof(ssid), "%s", g_apSsid.c_str());
        ipToStr(WiFi.softAPIP(), ip, sizeof(ip));
    } else {
        mode = 0;
        snprintf(ssid, sizeof(ssid), "Bagli degil");
        snprintf(ip, sizeof(ip), "--");
    }
    int16_t bars = (mode == 1) ? (int16_t)wifiBarCount(rssi) : 0;

    bool wifiChanged = fullRedraw || mode != cMode || bars != cBars ||
                       strcmp(ssid, cSsid) != 0 || strcmp(ip, cIp) != 0 ||
                       (mode == 1 && abs(rssi - cRssi) >= 3);
    if (wifiChanged) {
        cMode = mode; cBars = bars; cRssi = rssi;
        snprintf(cSsid, sizeof(cSsid), "%s", ssid);
        snprintf(cIp, sizeof(cIp), "%s", ip);

        g_display.fillRoundRect(10, 44, 220, 64, 8, CZ_DARK_NAVY);
        g_display.drawRoundRect(10, 44, 220, 64, 8, CZ_DARK_GRAY);

        uint16_t nameColor = (mode == 1) ? CZ_WHITE : (mode == 2 ? CZ_ORANGE : CZ_RED);
        uint16_t ipColor   = (mode == 1) ? CZ_EMERALD : (mode == 2 ? CZ_ORANGE : CZ_GRAY);

        // Satir 1: ag adi (sigan en buyuk font), sagda sinyal cubuklari
        drawFittedText(ssid, 20, 68, (mode == 1) ? 166 : 196, nameColor);
        // Satir 2: IP adresi (buyuk, kalin), sagda dBm
        drawFittedText(ip, 20, 96, (mode == 1) ? 152 : 196, ipColor);

        if (mode == 1) {
            for (int16_t i = 0; i < 5; i++) {
                int16_t bh = 2 + i * 2;
                g_display.fillRect(192 + i * 5, 62 - bh, 3, bh, i < bars ? CZ_EMERALD : CZ_DARK_GRAY);
            }
            char db[14];
            snprintf(db, sizeof(db), "%d dBm", rssi);
            g_display.setTextSize(1);
            g_display.setTextColor(CZ_GRAY);
            g_display.setCursor(222 - (int16_t)strlen(db) * 6, 89);
            g_display.print(db);
        }
    }

    // --- SENSOR KUTUSU: onay (tik) / hata (carpi) ---
    int16_t sensorKey = !g_sensorConnected ? 0 : (g_isStabilized ? 2 : 1);
    if (fullRedraw || sensorKey != cSensor) {
        cSensor = sensorKey;
        g_display.fillRoundRect(10, 114, 220, 46, 8, CZ_DARK_NAVY);
        g_display.drawRoundRect(10, 114, 220, 46, 8, sensorKey == 0 ? CZ_RED : CZ_DARK_GRAY);
        g_display.setTextSize(2);
        g_display.setTextColor(CZ_GRAY);
        g_display.setCursor(20, 120);
        g_display.print("SENSOR");
        g_display.setCursor(100, 120);
        g_display.setTextColor(sensorKey == 0 ? CZ_RED : CZ_EMERALD);
        g_display.print(sensorKey == 0 ? "HATA" : "Tamam");
        g_display.setTextSize(1);
        g_display.setCursor(20, 144);
        if (sensorKey == 0) {
            g_display.setTextColor(CZ_RED);
            g_display.print("Yeniden baglaniyor...");
        } else if (sensorKey == 1) {
            g_display.setTextColor(CZ_ORANGE);
            g_display.print("Stabilize oluyor...");
        } else {
            g_display.setTextColor(CZ_GRAY);
            g_display.print("Stabil");
        }
        if (sensorKey == 0) drawIconCross(204, 137, 14, CZ_RED);
        else drawIconCheck(204, 137, 14, CZ_EMERALD);
    }

    // --- BELLEK KUTUSU ---
    int16_t hist = (int16_t)g_historyCount;
    if (fullRedraw || hist != cHist) {
        cHist = hist;
        g_display.fillRoundRect(10, 166, 220, 50, 8, CZ_DARK_NAVY);
        g_display.drawRoundRect(10, 166, 220, 50, 8, CZ_DARK_GRAY);
        g_display.setTextSize(2);
        g_display.setTextColor(CZ_GRAY);
        g_display.setCursor(20, 173);
        g_display.print("Bellek:");
        g_display.setTextColor(CZ_WHITE);
        g_display.print((int)g_historyCount);
        g_display.print("/");
        g_display.print((int)MAX_HISTORY);

        int16_t pct = (int16_t)constrain((int)((g_historyCount * 100) / MAX_HISTORY), 0, 100);
        g_display.fillRect(20, 202, 200, 8, CZ_DARK_GRAY);
        g_display.fillRect(20, 202, (200 * pct) / 100, 8, CZ_EMERALD);
    }
}

// WIFI: QR metninde \ ; , : " karakterleri ters bolu ile kacirilir (standart)
static void wifiQrEscape(const char* in, char* out, size_t n) {
    size_t o = 0;
    for (size_t i = 0; in[i] && o + 2 < n; i++) {
        char c = in[i];
        if (c == '\\' || c == ';' || c == ',' || c == ':' || c == '"') out[o++] = '\\';
        out[o++] = c;
    }
    out[o] = '\0';
}

void drawAPInfoScreen(bool fullRedraw) {
    static int16_t s_infoY = 176;   // fullRedraw'da hesaplanir, dinamik satirlar kullanir

    auto centered = [](const char* txt, int16_t y, uint16_t col, uint8_t sz) {
        int16_t x1, y1; uint16_t w, h;
        g_display.setTextSize(sz);
        g_display.getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
        g_display.setCursor((240 - (int16_t)w) / 2, y);
        g_display.setTextColor(col);
        g_display.print(txt);
    };

    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        centered("WIFI BAGLANTISI", 6, CZ_WHITE, 2);

        // --- QR KOD: telefonun dogrudan cihazin kendi agina baglanmasini saglar ---
        // Ad/sifredeki ozel karakterler wifiQrEscape() ile kacirilir.
        char escS[80], escP[140], qrPayload[240];
        wifiQrEscape(g_apSsid.c_str(), escS, sizeof(escS));
        wifiQrEscape(g_apPass.c_str(), escP, sizeof(escP));
        snprintf(qrPayload, sizeof(qrPayload), "WIFI:T:WPA;S:%s;P:%s;;", escS, escP);

        // ECC_MEDIUM bayt kapasitesi: v3=42, v4=62. Varsayilan (10 karakter sifre) v3'e sigar (eski gorunum);
        // kullanici daha uzun sifre secerse v4'e gecilir.
        static const uint8_t QR_CAP_M[4] = { 14, 26, 42, 62 };
        const size_t plen = strlen(qrPayload);
        uint8_t qrVer = 3;
        while (qrVer < 4 && plen > QR_CAP_M[qrVer - 1]) qrVer++;

        constexpr uint8_t QR_MAX_VERSION = 4;
        QRCode qrcode;
        uint8_t qrData[qrcode_getBufferSize(QR_MAX_VERSION)];
        int16_t boxY = 24, boxSize = 0;
        if (plen <= QR_CAP_M[3] && qrcode_initText(&qrcode, qrData, qrVer, ECC_MEDIUM, qrPayload) >= 0) {
            const int16_t QR_PIXEL = (qrcode.size <= 29) ? 4 : 3;   // v3: 4 px/modul, v4: 3 px/modul
            const int16_t QR_QUIET = 4 * QR_PIXEL;                  // QR standardi: en az 4 modul sessiz bolge
            int16_t qrDrawSize = qrcode.size * QR_PIXEL;
            boxSize = qrDrawSize + 2 * QR_QUIET;
            int16_t qrX = (240 - qrDrawSize) / 2;
            int16_t qrY = boxY + QR_QUIET;

            // Beyaz zemin + 4 modullik sessiz bolge (okunabilirlik icin sart)
            g_display.fillRect(qrX - QR_QUIET, boxY, boxSize, boxSize, CZ_WHITE);
            for (uint8_t y = 0; y < qrcode.size; y++) {
                for (uint8_t x = 0; x < qrcode.size; x++) {
                    if (qrcode_getModule(&qrcode, x, y)) {
                        g_display.fillRect(qrX + x * QR_PIXEL, qrY + y * QR_PIXEL, QR_PIXEL, QR_PIXEL, CZ_BLACK);
                    }
                }
            }
        } else {
            centered("QR olusturulamadi", boxY + 40, CZ_RED, 1);
            boxSize = 100;
        }

        s_infoY = boxY + boxSize + 4;

        char buf[48];
        snprintf(buf, sizeof(buf), "Ag: %s", g_apSsid.c_str());
        centered(buf, s_infoY, CZ_AMBER, 2);
        snprintf(buf, sizeof(buf), "Sifre: %s", g_apPass.c_str());
        centered(buf, s_infoY + 19, CZ_ICE_BLUE, strlen(buf) <= 19 ? 2 : 1);   // uzun sifre sigsin diye kucuk font
    }

    // --- DINAMIK SATIRLAR (her cagrida; sadece kucuk alanlar yeniden cizilir) ---
    char dbuf[56];
    g_display.fillRect(0, s_infoY + 38, 240, 12, CZ_BLACK);
    snprintf(dbuf, sizeof(dbuf), "IP: %s   Bagli: %u", WiFi.softAPIP().toString().c_str(), (unsigned)WiFi.softAPgetStationNum());
    centered(dbuf, s_infoY + 40, CZ_GRAY, 1);

}

// Web arayuzu QR'i: telefon Wi-Fi'ye baglandiktan sonra okutunca tarayicida http://192.168.4.1 acilir
void drawUrlInfoScreen(bool fullRedraw) {
    if (!fullRedraw) return;          // statik ekran: sadece ekran degisince bir kez cizilir
    g_display.fillScreen(CZ_BLACK);
    drawCenteredText("WEB ARAYUZU", 6, CZ_WHITE, 2);

    char url[40], host[32];
    snprintf(host, sizeof(host), "%s", WiFi.softAPIP().toString().c_str());
    snprintf(url, sizeof(url), "http://%s", host);

    constexpr uint8_t QR_VERSION = 3;                 // M seviyesinde 42 bayt: "http://xxx.xxx.xxx.xxx" yeter
    QRCode qrcode;
    uint8_t qrData[qrcode_getBufferSize(QR_VERSION)];
    int16_t boxY = 26, boxSize = 100;
    if (qrcode_initText(&qrcode, qrData, QR_VERSION, ECC_MEDIUM, url) >= 0) {
        const int16_t PX    = 4;                      // modul basina 4 px
        const int16_t QUIET = 4 * PX;                 // 4 modul sessiz bolge
        int16_t drawSize = qrcode.size * PX;
        boxSize = drawSize + 2 * QUIET;
        int16_t qx = (240 - drawSize) / 2, qy = boxY + QUIET;
        g_display.fillRect(qx - QUIET, boxY, boxSize, boxSize, CZ_WHITE);
        for (uint8_t y = 0; y < qrcode.size; y++)
            for (uint8_t x = 0; x < qrcode.size; x++)
                if (qrcode_getModule(&qrcode, x, y))
                    g_display.fillRect(qx + x * PX, qy + y * PX, PX, PX, CZ_BLACK);
    } else {
        drawCenteredText("QR olusturulamadi", boxY + 40, CZ_RED, 1);
    }
    int16_t ty = boxY + boxSize + 6;
    drawCenteredText(host, ty, CZ_AMBER, 2);
    drawCenteredText("Once WiFi'ye baglanin", ty + 24, CZ_GRAY, 1);
}

void advanceScreen() {
    // Dongu: 0..3 = web'den secilebilen ekranlar, 4 = Wi-Fi QR, 5 = Web QR (ikisi de her zaman dongude)
    uint8_t tries = 0;
    do {
        g_screenIndex = (g_screenIndex + 1) % 6;
        tries++;
    } while (g_screenIndex < 4 && !((g_screenEnabledMask >> g_screenIndex) & 0x01) && tries < 6);
    switch (g_screenIndex) {
        case 0: g_currentScreen = ScreenID::MAIN_DIGITAL; break;
        case 1: g_currentScreen = ScreenID::DUAL_GAUGE; break;
        case 2: g_currentScreen = ScreenID::GRAPH; break;
        case 3: g_currentScreen = ScreenID::STATUS; break;
        case 4: g_currentScreen = ScreenID::AP_INFO; break;
        default: g_currentScreen = ScreenID::URL_INFO; break;
    }
}

void updateScreen() {
    unsigned long currentMillis = millis();

    if (g_currentScreen == ScreenID::SPLASH) {
        if ((currentMillis - g_lastScreenSwitch) > ((unsigned long)g_params.startupDurationSec * 1000UL)) {
            g_currentScreen = ScreenID::AP_INFO;     // acilista once baglanti QR'i gosterilir
            g_screenIndex = 4;
            g_lastScreenSwitch = currentMillis;
        }
    } else if (!g_autoCyclePaused) {
        unsigned long dwell = (g_currentScreen == ScreenID::AP_INFO || g_currentScreen == ScreenID::URL_INFO)
                                  ? AP_INFO_CYCLE_MS
                                  : ((unsigned long)g_params.screenCycleSec * 1000UL);
        if ((currentMillis - g_lastScreenSwitch) > dwell) {
            advanceScreen();
            g_lastScreenSwitch = currentMillis;
        }
    }

    // AP_INFO ekranindaki dinamik satirlar (IP/bagli cihaz sayisi) her cagrida guncellenir (sensor verisini beklemeden)
    bool apInfoNeedsTick = (g_currentScreen == ScreenID::AP_INFO);

    if (g_sensorDataUpdated || g_currentScreen != g_lastScreen || apInfoNeedsTick) {
        bool fullRedraw = (g_currentScreen != g_lastScreen);  // sadece ekran degisince tam yeniden ciz
        g_sensorDataUpdated = false;
        switch (g_currentScreen) {
            case ScreenID::SPLASH:       if (fullRedraw) drawSplashScreen(); break;
            case ScreenID::MAIN_DIGITAL: drawMainDigital(fullRedraw); break;
            case ScreenID::DUAL_GAUGE:   drawDualGauge(fullRedraw); break;
            case ScreenID::GRAPH:        drawGraphScreen(fullRedraw); break;
            case ScreenID::STATUS:       drawStatusScreen(fullRedraw); break;
            case ScreenID::AP_INFO:      drawAPInfoScreen(fullRedraw); break;
            case ScreenID::URL_INFO:     drawUrlInfoScreen(fullRedraw); break;
        }
        g_lastScreen = g_currentScreen;
    } else if (g_currentScreen == ScreenID::MAIN_DIGITAL || g_currentScreen == ScreenID::DUAL_GAUGE) {
        drawStatusBar(false);
    }
}

// ============================================================================
// BOLUM 12: SENSOR FONKSIYONLARI
// ============================================================================

bool initSHT45(bool warmup) {
    logMessage("SHT45 baslatiliyor...");
    if (!g_sht45.begin(&I2C_Wire)) {
        logMessage("HATA: SHT45 bulunamadi!");
        return false;
    }
    g_sht45.setPrecision(SHT4X_HIGH_PRECISION);
    g_sht45.setHeater(SHT4X_NO_HEATER);
    if (warmup) {   // sadece acilista; yeniden baglanmada dongu bloklanmaz
        for (int i = 0; i < 5; i++) {
            sensors_event_t t, h;
            g_sht45.getEvent(&h, &t);
            delay(100);
        }
    }
    logMessage("SHT45 basarili.");
    return true;
}

void scanI2C() {
    logMessage("I2C taramasi basladi...");
    byte error, address;
    int deviceCount = 0;
    for (address = 1; address < 127; address++) {
        I2C_Wire.beginTransmission(address);
        error = I2C_Wire.endTransmission();
        if (error == 0) {
            char buf[32];
            snprintf(buf, sizeof(buf), "I2C cihaz: 0x%02X", address);
            logMessage(buf);
            deviceCount++;
        }
    }
    char buf[48];
    snprintf(buf, sizeof(buf), "Toplam %d I2C cihaz bulundu.", deviceCount);
    logMessage(buf);
}

void readSensors() {
    static unsigned long lastReconnectAttempt = 0;
    static unsigned long onlineSince = 0;
    static uint8_t failCount = 0;
    unsigned long currentMillis = millis();

    if (!g_sensorConnected) {
        if ((currentMillis - lastReconnectAttempt) >= ((unsigned long)g_intervals.shtReconnectSec * 1000UL)) {
            lastReconnectAttempt = currentMillis;
            g_sensorConnected = initSHT45(false);
            if (g_sensorConnected) failCount = 0;
        }
        return;
    }

    sensors_event_t humidity, temp_event;
    bool ok = g_sht45.getEvent(&humidity, &temp_event) &&
              !isnan(temp_event.temperature) && !isnan(humidity.relative_humidity);
    if (ok) {
        failCount = 0;
        g_rawTemp = temp_event.temperature;
        g_rawHum  = humidity.relative_humidity;
        applyCalibration();
        g_minuteBuffer.push(g_calibratedTemp, g_calibratedHum);
        if (onlineSince == 0) onlineSince = currentMillis;
        if (!g_isStabilized && (currentMillis - onlineSince) >= 30000UL) {
            g_isStabilized = true;   // sensor 30 sn kesintisiz veri verdi
        }
        char buf[64];
        snprintf(buf, sizeof(buf), "Sensor: %.2fC, %.1f%%", g_calibratedTemp, g_calibratedHum);
        logMessage(buf);
    } else {
        failCount++;
        char buf[48];
        snprintf(buf, sizeof(buf), "SHT45 okuma hatasi! (%u/3)", (unsigned)failCount);
        logMessage(buf);
        if (failCount >= 3) {            // gecici tek hata sensoru dusurmesin
            failCount = 0;
            onlineSince = 0;
            g_sensorConnected = false;
            g_isStabilized = false;
            g_rawTemp = NAN;
            g_rawHum  = NAN;
            applyCalibration();          // kalibre degerler de NAN: eski deger "gecerli" gorunmez
            g_minuteBuffer.clear();
            lastReconnectAttempt = currentMillis;
        }
    }
}

void applyCalibration() {
    g_calibratedTemp = isnan(g_rawTemp) ? NAN : g_rawTemp + g_calibration.tempOffset;
    g_calibratedHum  = isnan(g_rawHum)  ? NAN : clampF(g_rawHum + g_calibration.humOffset, 0.0f, 100.0f);
}

void processMinuteAverage() {
    if (!g_minuteBuffer.hasEnoughSamples()) return;

    unsigned long currentMillis = millis();
    if ((currentMillis - g_lastHistoryLog) < g_intervals.historyLogMs) return;
    g_lastHistoryLog = currentMillis;

    float filteredTemp[60];
    float filteredHum[60];
    size_t nTemp = filterOutliers(g_minuteBuffer.tempSamples, g_minuteBuffer.sampleCount, filteredTemp);
    size_t nHum  = filterOutliers(g_minuteBuffer.humSamples,  g_minuteBuffer.sampleCount, filteredHum);

    if (nTemp == 0 || nHum == 0) {
        g_minuteBuffer.clear();
        return;
    }

    float avgTemp = 0, avgHum = 0;
    for (size_t i = 0; i < nTemp; i++) avgTemp += filteredTemp[i];
    for (size_t i = 0; i < nHum;  i++) avgHum  += filteredHum[i];
    avgTemp /= nTemp;
    avgHum  /= nHum;

    float stdTemp = calculateStdDev(filteredTemp, nTemp);
    float stdHum  = calculateStdDev(filteredHum, nHum);

    uint8_t quality = 0;
    if (stdTemp > 0.1f || stdHum > 0.5f) quality = 1;
    if (stdTemp > 0.2f || stdHum > 1.0f) quality = 2;
    if (nTemp < g_minuteBuffer.requiredSamples()) quality = 3;

    HistoryRecord record;
    record.timestamp   = g_timeSynced ? (uint32_t)time(nullptr) : (uint32_t)(millis() / 1000UL);   // senkron yoksa: acilistan beri sn (sonra gercek saate cevrilir)
    record.temperature = avgTemp;
    record.humidity    = avgHum;
    record.sampleCount = (uint8_t)nTemp;
    record.tempStdDev  = stdTemp;
    record.humStdDev   = stdHum;
    record.qualityFlag = quality;

    g_historyBuffer[g_historyIndex] = record;
    g_historyIndex = (g_historyIndex + 1) % MAX_HISTORY;
    if (g_historyCount < MAX_HISTORY) g_historyCount++;
    g_historySeq++;

    g_minuteBuffer.clear();
    char buf[96];
    snprintf(buf, sizeof(buf), "Kayit: %.2fC +/-%.2f, %.1f%% +/-%.1f", avgTemp, stdTemp, avgHum, stdHum);
    logMessage(buf);
}

size_t filterOutliers(const float* input, size_t count, float* output) {
    if (count < 3) {
        for (size_t i = 0; i < count; i++) output[i] = input[i];
        return count;
    }
    float mean = 0;
    for (size_t i = 0; i < count; i++) mean += input[i];
    mean /= count;

    float variance = 0;
    for (size_t i = 0; i < count; i++) variance += (input[i] - mean) * (input[i] - mean);
    float stdDev = sqrt(variance / count);

    size_t outCount = 0;
    for (size_t i = 0; i < count; i++) {
        if (fabs(input[i] - mean) <= 3.0f * stdDev) {
            output[outCount++] = input[i];
        }
    }
    return outCount;
}

float calculateStdDev(const float* values, size_t count) {
    if (count < 2) return 0.0f;
    float mean = 0;
    for (size_t i = 0; i < count; i++) mean += values[i];
    mean /= count;
    float variance = 0;
    for (size_t i = 0; i < count; i++) variance += (values[i] - mean) * (values[i] - mean);
    return sqrt(variance / count);
}

void handleButton() {
    // Non-blocking debounce - loop() akisini hicbir sekilde bloklamaz
    bool reading = digitalRead(Hardware::BUTTON_PIN);
    unsigned long now = millis();

    if (reading != g_buttonLastReading) {
        g_buttonLastDebounceTime = now;
    }

    if ((now - g_buttonLastDebounceTime) > BUTTON_DEBOUNCE_MS) {
        if (reading != g_buttonStableState) {
            g_buttonStableState = reading;

            if (g_buttonStableState == LOW) {
                // Butona yeni basildi
                g_buttonPressStartTime = now;
                g_buttonLongPressHandled = false;
            } else {
                // Buton yeni birakildi - eger uzun basis zaten islendiyse kisa basis tetiklenmez
                if (!g_buttonLongPressHandled) {
                    // KISA BASIS: bir sonraki ekrana manuel gec, otomatik dongu sayacini sifirla
                    advanceScreen();
                    g_lastScreenSwitch = now;
                    logMessage("Buton: kisa basis, ekran degistirildi.");
                }
            }
        }
    }

    // UZUN BASIS tespiti (buton hala basiliyken, birakilmayi beklemeden tetiklenir)
    if (g_buttonStableState == LOW && !g_buttonLongPressHandled) {
        if ((now - g_buttonPressStartTime) >= BUTTON_LONGPRESS_MS) {
            g_buttonLongPressHandled = true;
            g_autoCyclePaused = !g_autoCyclePaused;
            logMessage(g_autoCyclePaused ? "Buton: uzun basis, oto-dongu DURDURULDU." : "Buton: uzun basis, oto-dongu DEVAM ETTIRILDI.");
        }
    }

    g_buttonLastReading = reading;
}

// ============================================================================
// BOLUM 13: WiFi ve YONETIM FONKSIYONLARI
// ============================================================================

// ---- Kimlik bilgileri: kod sabiti + (web'den degistirildiyse) NVS ----
// NVS'te "<anahtar>" = web'den girilen deger, "<anahtar>B" = o sirada kodda yazan deger.
// Acilista: kayit varsa VE kodtaki deger hala ayniysa web degeri kullanilir. Kodtaki deger degistiyse
// (yeni yukleme) kod kazanir ve eski web degisikligi silinir. Eski/uyumsuz kayitlar da boylece temizlenir.
static String resolveCredential(const char* key, const char* codeVal) {
    String bkey = String(key) + "B";
    String ov   = g_prefs.getString(key, "");
    String base = g_prefs.getString(bkey.c_str(), "");
    if (ov.length() > 0 && base == codeVal) return ov;
    if (ov.length() > 0 || base.length() > 0) {
        g_prefs.remove(key);
        g_prefs.remove(bkey.c_str());
        char buf[64];
        snprintf(buf, sizeof(buf), "Sifre (%s): kodtaki deger kullaniliyor.", key);
        logMessage(buf);
    }
    return String(codeVal);
}

void loadCredentials() {
    bool ok = g_prefs.begin("security", false);
    if (!ok) logMessage("UYARI: NVS 'security' acilamadi; kodtaki sifreler kullanilacak.");
    g_adminPass = ok ? resolveCredential("adminPw", WiFiConfig::ADMIN_PASS) : String(WiFiConfig::ADMIN_PASS);
    g_apPass    = ok ? resolveCredential("apPw",    WiFiConfig::AP_PASS)    : String(WiFiConfig::AP_PASS);
    g_otaPass   = ok ? resolveCredential("otaPw",   WiFiConfig::OTA_PASS)   : String(WiFiConfig::OTA_PASS);
    if (ok) g_prefs.end();
}

// Web'den degisen sifreyi NVS'e yazar ve geri okuyarak dogrular. Basarisizsa false.
static bool saveCredential(const char* key, const String& value, const char* codeVal) {
    String bkey = String(key) + "B";
    bool ok = g_prefs.begin("security", false);
    if (ok) {
        g_prefs.putString(key, value);
        g_prefs.putString(bkey.c_str(), codeVal);
        ok = (g_prefs.getString(key, "") == value);
        g_prefs.end();
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "Sifre kaydi (%s): %s", key, ok ? "OK" : "HATA");
    logMessage(buf);
    return ok;
}

// AP adini olusturur (kod sabiti, istenirse MAC eki). Sifreler loadCredentials() ile yuklenir.
void ensureSecrets() {
    if (WiFiConfig::AP_SSID_ADD_MAC) {
        uint8_t mac[6] = {0};
        esp_efuse_mac_get_default(mac);
        char ssid[40];
        snprintf(ssid, sizeof(ssid), "%s_%02X%02X", WiFiConfig::AP_SSID, mac[4], mac[5]);
        g_apSsid = ssid;
    } else {
        g_apSsid = WiFiConfig::AP_SSID;
    }
}

// Kalici SoftAP'i (yeniden) baslatir. Basarida web sunucuyu da (bir kez) baslatir.
bool startAccessPoint() {
    WiFi.persistent(false);              // bu surumde STA yok; flash'a WiFi ayari yazilmaz
    WiFi.mode(WIFI_AP);
    WiFi.setTxPower(WiFiConfig::AP_TX_POWER);
    ensureSecrets();

    bool ok = false;
    for (uint8_t i = 0; i < 3 && !ok; i++) {
        ok = WiFi.softAP(g_apSsid.c_str(), g_apPass.c_str(), WiFiConfig::AP_CHANNEL, 0, WiFiConfig::AP_MAX_CLIENTS);
        if (!ok) delay(300);
    }
    if (!ok) {
        logMessage("HATA: SoftAP baslatilamadi! 60 sn sonra yeniden denenecek.");
        g_currentState = SystemState::AP_TIMEOUT;
        return false;
    }
    g_currentState = SystemState::AP_MODE;
    g_apStartTime  = millis();

    char buf[96];
    snprintf(buf, sizeof(buf), "AP aktif: %s  IP: %s", g_apSsid.c_str(), WiFi.softAPIP().toString().c_str());
    logMessage(buf);
    // Kurtarma icin (kimse ekrani goremezse): seri monitore de yazilir
    Serial.printf("[AP] SSID=%s  SIFRE=%s\n", g_apSsid.c_str(), g_apPass.c_str());

    if (WiFiConfig::CAPTIVE_PORTAL) {
        g_dns.stop();
        g_dns.setErrorReplyCode(DNSReplyCode::NoError);
        g_dnsStarted = g_dns.start(53, "*", WiFi.softAPIP());
        logMessage(g_dnsStarted ? "Captive portal DNS aktif." : "UYARI: DNS baslatilamadi (captive portal yok).");
    }

    if (!g_webStarted) setupWebServer();
    return true;
}

void initWiFi() {
    startAccessPoint();
    g_lastScreenSwitch = millis();
}

// loop() ve setup() icinden cagrilir: olay bayraklari, ertelenmis yeniden baslatma, NTP
// RSSI global degiskende tutulur; bagliyken 2,5 sn'de bir okunur (ekran/web ayni degeri kullanir)
void updateRSSI(unsigned long now) {
    if (WiFi.status() != WL_CONNECTED) {
        g_rssi = 0;
        g_rssiLinkUp = false;
        return;
    }
    if (!g_rssiLinkUp || (now - g_lastRssiMs) >= 2500UL) {
        g_rssi = WiFi.RSSI();
        g_lastRssiMs = now;
        g_rssiLinkUp = true;
    }
}

void serviceWiFiEvents() {
    unsigned long now = millis();

    // AP baslatilamadiysa periyodik yeniden dene
    static unsigned long lastApRetry = 0;
    if (g_currentState == SystemState::AP_TIMEOUT && (now - lastApRetry) >= 60000UL) {
        lastApRetry = now;
        startAccessPoint();
    }

    if (g_restartPending && (long)(now - g_restartAtMs) >= 0) {
        g_restartPending = false;
        logMessage("Yeniden baslatiliyor...");
        delay(100);
        ESP.restart();
    }
}

// ============================================================================
// BOLUM 14: AYARLAR YUKLEME/KAYDETME
// ============================================================================

void loadAllSettings() {
    g_prefs.begin("intervals", true);
    g_intervals.sensorReadMs    = g_prefs.getUShort("sensorMs",  1000);
    g_intervals.oledRefreshMs   = g_prefs.getUShort("oledMs",    500);
    g_intervals.webRefreshMs    = g_prefs.getUShort("webMs",     2000);
    g_intervals.historyLogMs    = g_prefs.getUInt("histMs",      60000);
    g_intervals.apTimeoutSec    = g_prefs.getUShort("apTimeout", 180);
    g_intervals.shtReconnectSec = g_prefs.getUShort("shtRec",    20);
    g_prefs.end();

    g_prefs.begin("calibration", true);
    g_calibration.tempOffset   = g_prefs.getFloat("tempOff",  0.0f);
    g_calibration.humOffset    = g_prefs.getFloat("humOff",   0.0f);
    g_calibration.lastCalTime  = g_prefs.getUInt("calTime",   0);
    g_calibration.validityDays = g_prefs.getUShort("validDays", 90);
    g_prefs.end();

    g_prefs.begin("params", true);
    g_params.samplesPerMinute   = g_prefs.getUChar("sampMin",   60);
    g_params.maxHistoryMinutes  = g_prefs.getUChar("maxHist",   30);
    g_params.startupDurationSec = g_prefs.getUChar("startDur",  3);
    g_params.screenCycleSec     = g_prefs.getUChar("scrCycle",  5);
    g_screenEnabledMask         = g_prefs.getUChar("scrMask",   SCREEN_MASK_ALL);
    g_brightness                = g_prefs.getUChar("bright",    100);
    if (g_screenEnabledMask == 0) g_screenEnabledMask = SCREEN_MASK_ALL;  // guvenlik: hicbiri secili degilse hepsini ac
    g_prefs.end();

    loadCredentials();   // kod sabitleri + (varsa) web'den degistirilmis kalici sifreler

    // Bozuk/sinir disi NVS degerlerine karsi koruma
    g_intervals.sensorReadMs    = (uint16_t)clampL(g_intervals.sensorReadMs,    250, 60000);
    g_intervals.oledRefreshMs   = (uint16_t)clampL(g_intervals.oledRefreshMs,   100, 5000);
    g_intervals.webRefreshMs    = (uint16_t)clampL(g_intervals.webRefreshMs,    500, 60000);
    g_intervals.historyLogMs    = (uint32_t)clampL(g_intervals.historyLogMs,    5000, 3600000);
    g_intervals.apTimeoutSec    = (uint16_t)clampL(g_intervals.apTimeoutSec,    30, 3600);
    g_intervals.shtReconnectSec = (uint16_t)clampL(g_intervals.shtReconnectSec, 5, 300);
    if (isnan(g_calibration.tempOffset)) g_calibration.tempOffset = 0.0f;
    if (isnan(g_calibration.humOffset))  g_calibration.humOffset  = 0.0f;
    g_calibration.tempOffset    = clampF(g_calibration.tempOffset, -5.0f, 5.0f);
    g_calibration.humOffset     = clampF(g_calibration.humOffset, -10.0f, 10.0f);
    g_calibration.validityDays  = (uint16_t)clampL(g_calibration.validityDays,  1, 3650);
    g_params.samplesPerMinute   = (uint8_t)clampL(g_params.samplesPerMinute,    2, 60);
    g_params.maxHistoryMinutes  = (uint8_t)clampL(g_params.maxHistoryMinutes,   1, (long)MAX_HISTORY);
    g_params.startupDurationSec = (uint8_t)clampL(g_params.startupDurationSec,  1, 10);
    g_params.screenCycleSec     = (uint8_t)clampL(g_params.screenCycleSec,      2, 60);
    g_brightness                = (uint8_t)clampL(g_brightness, 10, 100);
}

void saveAllSettings() {
    g_prefs.begin("intervals", false);
    g_prefs.putUShort("sensorMs",  g_intervals.sensorReadMs);
    g_prefs.putUShort("oledMs",    g_intervals.oledRefreshMs);
    g_prefs.putUShort("webMs",     g_intervals.webRefreshMs);
    g_prefs.putUInt("histMs",      g_intervals.historyLogMs);
    g_prefs.putUShort("apTimeout", g_intervals.apTimeoutSec);
    g_prefs.putUShort("shtRec",    g_intervals.shtReconnectSec);
    g_prefs.end();

    g_prefs.begin("calibration", false);
    g_prefs.putFloat("tempOff",    g_calibration.tempOffset);
    g_prefs.putFloat("humOff",     g_calibration.humOffset);
    g_prefs.putUInt("calTime",     g_calibration.lastCalTime);
    g_prefs.putUShort("validDays", g_calibration.validityDays);
    g_prefs.end();

    g_prefs.begin("params", false);
    g_prefs.putUChar("sampMin",   g_params.samplesPerMinute);
    g_prefs.putUChar("maxHist",   g_params.maxHistoryMinutes);
    g_prefs.putUChar("startDur",  g_params.startupDurationSec);
    g_prefs.putUChar("scrCycle",  g_params.screenCycleSec);
    g_prefs.putUChar("scrMask",   g_screenEnabledMask);
    g_prefs.putUChar("bright",    g_brightness);
    g_prefs.end();

    logMessage("Tum ayarlar kaydedildi.");
}

void factoryReset() {
    logMessage("Fabrika ayarlarina donuluyor...");
    g_prefs.begin("intervals",  false); g_prefs.clear(); g_prefs.end();
    g_prefs.begin("calibration",false); g_prefs.clear(); g_prefs.end();
    g_prefs.begin("params",     false); g_prefs.clear(); g_prefs.end();
    g_prefs.begin("security",   false); g_prefs.clear(); g_prefs.end();
    g_prefs.begin("wifi",       false); g_prefs.clear(); g_prefs.end();
    g_intervals.setDefaults();
    g_calibration.setDefaults();
    g_params.setDefaults();
    g_screenEnabledMask = SCREEN_MASK_ALL;
    g_brightness = 100;
    applyBrightness();
    // Web'den degistirilen sifreler NVS'ten silindi; yeniden baslatmada kodtaki degerlere donulur
    g_historyIndex = 0;
    g_historyCount = 0;
    g_historySeq++;
    logMessage("Fabrika ayarlari tamamlandi.");
}

// ============================================================================
// ============================================================================
// BOLUM 15: WEB SUNUCU FONKSIYONLARI
// ============================================================================

// Yonetim islemleri sifreyi JSON govdesinde ("pass") ister. Tarayici bunu kendiliginden eklemez
// (Basic Auth gibi onbellekten gitmez), bu yuzden baska sitelerden tetiklenen (CSRF) istekler gecemez.
uint8_t       g_authFails     = 0;
unsigned long g_authLockUntil = 0;

bool authorizeAdmin(const char* pass) {
    unsigned long now = millis();
    if (g_authLockUntil != 0 && (long)(now - g_authLockUntil) < 0) {
        g_server.send(429, "application/json", "{\"error\":\"Cok fazla hatali deneme. 1 dakika bekleyin.\"}");
        return false;
    }
    if (pass != nullptr && pass[0] != '\0' && g_adminPass.length() > 0 && g_adminPass == pass) {
        g_authFails = 0;
        g_authLockUntil = 0;
        return true;
    }
    if (++g_authFails >= 5) {          // 5 hatali denemeden sonra 60 sn kilit
        g_authFails = 0;
        g_authLockUntil = now + 60000UL;
        if (g_authLockUntil == 0) g_authLockUntil = 1;
    }
    g_server.send(401, "application/json", "{\"error\":\"Sifre hatali\"}");
    return false;
}

void setupWebServer() {
    
    // OTA: ayri OTA sifresi ayarlandiysa o, yoksa yonetici sifresi (ikisi de ilk acilista rastgele uretilir)
    String otaEff = (g_otaPass.length() >= 6) ? g_otaPass : g_adminPass;
    g_httpUpdater.setup(&g_server, "/update", WiFiConfig::ADMIN_USER, otaEff.c_str());
    // NOT: g_server.enableCORS() kullanilmiyor; salt-okunur GET yanitlari kendi basligini ekler.
    g_server.on("/",               HTTP_GET,  handleRoot);
    g_server.on("/api/live",       HTTP_GET,  handleData);
    g_server.on("/api/history",    HTTP_GET,  handleHistory);
    g_server.on("/api/calibration",HTTP_GET,  handleCalibration);
    g_server.on("/api/settings",   HTTP_POST, handleSettings);
    g_server.on("/api/restart",    HTTP_POST, handleRestart);
    g_server.on("/api/reset",      HTTP_POST, handleReset);
    g_server.on("/api/time",       HTTP_GET,  handleTimeGet);
    g_server.on("/api/time",       HTTP_POST, handleTimePost);
    g_server.on("/api/qr",         HTTP_GET,  handleQr);

    g_server.onNotFound([]() {
        // Captive portal: telefonun "internet var mi" kontrolleri (generate_204, hotspot-detect.html, connecttest.txt ...)
        // ve tum yabanci alan adlari web arayuzune yonlendirilir. /api/* istekleri yonlendirilmez.
        if (WiFiConfig::CAPTIVE_PORTAL && !g_server.uri().startsWith("/api/")) {
            g_server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
            g_server.sendHeader("Cache-Control", "no-store");
            g_server.send(302, "text/plain", "");
            return;
        }
        g_server.send(404, "text/plain", "Not Found");
    });
    g_server.begin();
    g_webStarted = true;
    logMessage("Web sunucu baslatildi.");
}

// Saat gelmeden kaydedilen kayitlar (timestamp < 1e9 = acilistan beri saniye) gercek saate cevrilir
void backfillTimestamps() {
    if (!g_timeSynced || g_historyCount == 0) return;
    uint32_t nowEpoch = (uint32_t)time(nullptr);
    uint32_t nowUp    = (uint32_t)(millis() / 1000UL);
    for (size_t i = 0; i < g_historyCount; i++) {
        HistoryRecord& r = const_cast<HistoryRecord&>(histAt(i));
        if (r.timestamp < 1000000000UL) {
            uint32_t age = (nowUp >= r.timestamp) ? (nowUp - r.timestamp) : 0;
            r.timestamp = (nowEpoch > age) ? (nowEpoch - age) : nowEpoch;
        }
    }
}

void handleRoot() {
    sendWebPage();
}

void sendWebPage() {
    g_server.sendHeader("Access-Control-Allow-Origin", "*");
    g_server.sendHeader("Connection", "close");
    g_server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    g_server.send(200, "text/html", "");

    const size_t CHUNK_SIZE = 512;
    char chunk[CHUNK_SIZE + 1];
    size_t chunkIdx = 0;

    const char* ptr = WEB_PAGE_PART1;
    char c;
    while ((c = pgm_read_byte(ptr++)) != 0) {
        chunk[chunkIdx++] = c;
        if (chunkIdx >= CHUNK_SIZE) {
            chunk[chunkIdx] = 0;
            g_server.sendContent(chunk);
            chunkIdx = 0;
        }
    }
    ptr = WEB_PAGE_PART2;
    while ((c = pgm_read_byte(ptr++)) != 0) {
        chunk[chunkIdx++] = c;
        if (chunkIdx >= CHUNK_SIZE) {
            chunk[chunkIdx] = 0;
            g_server.sendContent(chunk);
            chunkIdx = 0;
        }
    }
    if (chunkIdx > 0) {
        chunk[chunkIdx] = 0;
        g_server.sendContent(chunk);
    }
    g_server.sendContent("");
    logMessage("Web sayfasi gonderildi.");
}

void handleData() {
    g_server.sendHeader("Access-Control-Allow-Origin", "*");
    g_server.sendHeader("Cache-Control", "no-store");

    DynamicJsonDocument doc(5120);
    doc["temperature"]     = isnan(g_calibratedTemp) ? 0.0f : g_calibratedTemp;
    doc["humidity"]        = isnan(g_calibratedHum)  ? 0.0f : g_calibratedHum;
    doc["rawTemp"]         = isnan(g_rawTemp)         ? 0.0f : g_rawTemp;
    doc["rawHum"]          = isnan(g_rawHum)          ? 0.0f : g_rawHum;
    doc["tempValid"]       = !isnan(g_calibratedTemp);
    doc["humValid"]        = !isnan(g_calibratedHum);
    doc["timestamp"]       = getEpochTime();   // UTC; saat senkronu yoksa 0
    doc["timeValid"]       = g_timeSynced;
    doc["sensorConnected"] = g_sensorConnected;
    doc["stabilized"]      = g_isStabilized;
    doc["wifiConnected"]   = (g_currentState == SystemState::AP_MODE);   // v20: AP aktif mi
    doc["wifiRSSI"]        = g_rssi;
    doc["ipAddress"]       = WiFi.softAPIP().toString();
    doc["apClients"]       = WiFi.softAPgetStationNum();

    JsonObject settings = doc.createNestedObject("settings");
    settings["tempOffset"]      = g_calibration.tempOffset;
    settings["humidityOffset"]  = g_calibration.humOffset;
    settings["sensorInterval"]  = g_intervals.sensorReadMs;
    settings["webInterval"]     = g_intervals.webRefreshMs;
    settings["oledInterval"]    = g_intervals.oledRefreshMs;
    settings["apTimeout"]       = g_intervals.apTimeoutSec;
    settings["historyInterval"] = g_intervals.historyLogMs;
    settings["screenMask"]      = g_screenEnabledMask;
    settings["brightness"]      = g_brightness;

    // Gecmis: ESKIDEN YENIYE sirali (grafik soldan saga zaman akisiyla cizilir)
    JsonArray history = doc.createNestedArray("recentHistory");
    size_t count = g_historyCount < 30 ? g_historyCount : 30;
    for (size_t i = g_historyCount - count; i < g_historyCount; i++) {
        const HistoryRecord& rec = histAt(i);
        JsonObject obj = history.createNestedObject();
        obj["time"]    = rec.timestamp;
        obj["temp"]    = rec.temperature;
        obj["hum"]     = rec.humidity;
        obj["quality"] = rec.qualityFlag;
    }

    String response;
    serializeJson(doc, response);
    g_server.send(200, "application/json", response);
}

void handleHistory() {
    g_server.sendHeader("Access-Control-Allow-Origin", "*");
    g_server.sendHeader("Cache-Control", "no-store");

    int minutes = g_server.arg("min").toInt();
    if (minutes != 10 && minutes != 20 && minutes != 30) minutes = 10;

    // Kayit araligi ayarlanabilir oldugu icin istenen dakika kayit sayisina cevrilir
    uint32_t logMs = g_intervals.historyLogMs < 1000 ? 1000 : g_intervals.historyLogMs;
    uint32_t requested = ((uint32_t)minutes * 60000UL) / logMs;
    if (requested < 1) requested = 1;
    if (requested > MAX_HISTORY) requested = MAX_HISTORY;
    size_t available = g_historyCount < requested ? g_historyCount : (size_t)requested;

    DynamicJsonDocument doc(5120);
    doc["range"]     = String(minutes) + "min";
    doc["requested"] = (int)requested;
    doc["available"] = (int)g_historyCount;
    doc["returned"]  = (int)available;

    float sumTemp = 0, sumHum = 0;
    int validCount = 0;
    JsonArray dataArray = doc.createNestedArray("data");

    // ESKIDEN YENIYE sirali
    for (size_t i = g_historyCount - available; i < g_historyCount; i++) {
        const HistoryRecord& rec = histAt(i);
        JsonObject obj = dataArray.createNestedObject();
        obj["time"]    = rec.timestamp;
        obj["temp"]    = rec.temperature;
        obj["hum"]     = rec.humidity;
        obj["quality"] = rec.qualityFlag;
        obj["samples"] = rec.sampleCount;
        sumTemp += rec.temperature;
        sumHum  += rec.humidity;
        validCount++;
    }
    if (validCount > 0) {
        doc["avgTemp"] = sumTemp / validCount;
        doc["avgHum"]  = sumHum / validCount;
    } else {
        doc["avgTemp"] = 0;
        doc["avgHum"]  = 0;
    }

    String response;
    serializeJson(doc, response);
    g_server.send(200, "application/json", response);
    char buf[64];
    snprintf(buf, sizeof(buf), "History istegi: %ddk, %u kayit", minutes, (unsigned)available);
    logMessage(buf);
}

void handleCalibration() {
    g_server.sendHeader("Access-Control-Allow-Origin", "*");
    g_server.sendHeader("Cache-Control", "no-store");

    uint32_t now = getEpochTime();
    DynamicJsonDocument doc(512);
    doc["tempOffset"]   = g_calibration.tempOffset;
    doc["humOffset"]    = g_calibration.humOffset;
    doc["lastCalTime"]  = g_calibration.lastCalTime;
    doc["validityDays"] = g_calibration.validityDays;
    doc["isValid"]      = (now != 0 && g_calibration.lastCalTime != 0 && now >= g_calibration.lastCalTime &&
                           (now - g_calibration.lastCalTime) < ((uint32_t)g_calibration.validityDays * 86400UL));

    String response;
    serializeJson(doc, response);
    g_server.send(200, "application/json", response);
}

void handleSettings() {

    String body = g_server.arg("plain");
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, body);
    if (error) {
        g_server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
        return;
    }
    if (!authorizeAdmin(doc["pass"] | "")) return;

    // --- 1) Dogrulama: hicbir sey uygulanmadan once ---
    uint8_t newMask = g_screenEnabledMask;
    if (!doc["screenMask"].isNull()) {
        newMask = doc["screenMask"].as<uint8_t>() & SCREEN_MASK_ALL;
        if (newMask == 0) {
            g_server.send(400, "application/json", "{\"error\":\"En az bir ekran secili olmalidir\"}");
            return;
        }
    }
    String newPass;
    if (!doc["adminPass"].isNull()) {
        newPass = doc["adminPass"].as<String>();
        if (newPass.length() < 6 || newPass.length() > 32) {
            g_server.send(400, "application/json", "{\"error\":\"Sifre 6-32 karakter olmali\"}");
            return;
        }
    }

    String newApPass, newOtaPass;
    if (!doc["apPass"].isNull()) {
        newApPass = doc["apPass"].as<String>();
        bool okAp = (newApPass.length() >= 8 && newApPass.length() <= 24);
        for (size_t i = 0; okAp && i < newApPass.length(); i++) {
            char c = newApPass[i];
            if (!(isalnum((unsigned char)c) || strchr("-_.@#!+=", c))) okAp = false;
        }
        if (!okAp) {
            g_server.send(400, "application/json", "{\"error\":\"AP sifresi 8-24 karakter; harf, rakam ve - _ . @ # ! + = olmali\"}");
            return;
        }
    }
    if (!doc["otaPass"].isNull()) {
        newOtaPass = doc["otaPass"].as<String>();
        if (newOtaPass.length() < 6 || newOtaPass.length() > 32) {
            g_server.send(400, "application/json", "{\"error\":\"OTA sifresi 6-32 karakter olmali\"}");
            return;
        }
    }

    // --- 2) Uygulama (degerler guvenli araliga sikistirilir) ---
    bool calChanged = false;
    if (!doc["temp"].isNull()) {
        float v = clampF(doc["temp"].as<float>(), -5.0f, 5.0f);
        if (fabsf(v - g_calibration.tempOffset) > 0.0001f) calChanged = true;
        g_calibration.tempOffset = v;
    }
    if (!doc["hum"].isNull()) {
        float v = clampF(doc["hum"].as<float>(), -10.0f, 10.0f);
        if (fabsf(v - g_calibration.humOffset) > 0.0001f) calChanged = true;
        g_calibration.humOffset = v;
    }
    if (!doc["sensorInterval"].isNull())  g_intervals.sensorReadMs  = (uint16_t)clampL(doc["sensorInterval"].as<long>(),  250, 60000);
    if (!doc["webInterval"].isNull())     g_intervals.webRefreshMs  = (uint16_t)clampL(doc["webInterval"].as<long>(),     500, 60000);
    if (!doc["oledInterval"].isNull())    g_intervals.oledRefreshMs = (uint16_t)clampL(doc["oledInterval"].as<long>(),    100, 5000);
    if (!doc["apTimeout"].isNull())       g_intervals.apTimeoutSec  = (uint16_t)clampL(doc["apTimeout"].as<long>(),       30, 3600);
    if (!doc["historyInterval"].isNull()) g_intervals.historyLogMs  = (uint32_t)clampL(doc["historyInterval"].as<long>(), 5000, 3600000);
    if (!doc["brightness"].isNull()) {
        g_brightness = (uint8_t)clampL(doc["brightness"].as<long>(), 10, 100);
        applyBrightness();
    }
    g_screenEnabledMask = newMask;

    bool restartNeeded = false;
    bool credFail = false;
    if (newPass.length() > 0 && newPass != g_adminPass) {
        g_adminPass = newPass;
        if (!saveCredential("adminPw", g_adminPass, WiFiConfig::ADMIN_PASS)) credFail = true;
        restartNeeded = true;   // OTA (/update) yeni sifreyi yeniden baslatmada alir
    }
    if (newApPass.length() > 0 && newApPass != g_apPass) {
        g_apPass = newApPass;
        if (!saveCredential("apPw", g_apPass, WiFiConfig::AP_PASS)) credFail = true;
        restartNeeded = true;   // yeni AP sifresi yeniden baslatmada devreye girer; telefon yeniden baglanir
    }
    if (newOtaPass.length() > 0 && newOtaPass != g_otaPass) {
        g_otaPass = newOtaPass;
        if (!saveCredential("otaPw", g_otaPass, WiFiConfig::OTA_PASS)) credFail = true;
        restartNeeded = true;
    }

    // Kalibrasyon tarihi sadece ofset gercekten degistiyse ve saat gecerliyse guncellenir
    if (calChanged && getEpochTime() != 0) g_calibration.lastCalTime = getEpochTime();

    saveAllSettings();
    if (credFail) {
        g_server.send(500, "application/json", "{\"error\":\"Sifre kalici olarak kaydedilemedi (NVS yazma hatasi)\"}");
        return;
    }
    g_server.send(200, "application/json",
                  restartNeeded ? "{\"status\":\"ok\",\"message\":\"Ayarlar kaydedildi.\",\"restart\":true}"
                                : "{\"status\":\"ok\",\"message\":\"Ayarlar kaydedildi.\",\"restart\":false}");
    if (restartNeeded) {
        g_restartPending = true;
        g_restartAtMs = millis() + 1500UL;
    }
}

void handleRestart() {
    DynamicJsonDocument doc(256);
    if (deserializeJson(doc, g_server.arg("plain"))) {
        g_server.send(400, "application/json", "{\"error\":\"Gecersiz istek\"}");
        return;
    }
    if (!authorizeAdmin(doc["pass"] | "")) return;
    g_server.send(200, "application/json", "{\"status\":\"restarting\"}");
    g_restartPending = true;
    g_restartAtMs = millis() + 500UL;
}

void handleReset() {
    DynamicJsonDocument doc(256);
    if (deserializeJson(doc, g_server.arg("plain"))) {
        g_server.send(400, "application/json", "{\"error\":\"Gecersiz istek\"}");
        return;
    }
    if (!authorizeAdmin(doc["pass"] | "")) return;
    factoryReset();
    g_server.send(200, "application/json", "{\"status\":\"reset\"}");
    g_restartPending = true;
    g_restartAtMs = millis() + 800UL;
}

// ============================================================================
// BOLUM 16: ZAMAN ve YARDIMCI FONKSIYONLARI
// ============================================================================

// ---- Telefon saatiyle ayarlama (internet yok) ----
// GET /api/time  : {"nonce":N,"synced":bool,"epoch":E}  (nonce tek kullanimliktir, 120 sn gecerli)
// POST /api/time : {"epoch":E,"nonce":N[,"pass":"..."]}
//   - Saat henuz ayarli degilse sifresiz kabul edilir (sayfa acilinca otomatik).
//   - Saat zaten ayarliysa yonetici sifresi gerekir (elle yeniden esitleme).
// CORS basligi bilerek EKLENMEZ: baska bir sitedeki sayfa nonce'u okuyamaz, dolayisiyla saati ayarlayamaz.
void handleTimeGet() {
    g_server.sendHeader("Cache-Control", "no-store");
    g_timeNonce   = esp_random() | 1UL;
    g_timeNonceMs = millis();
    char buf[96];
    snprintf(buf, sizeof(buf), "{\"nonce\":%lu,\"synced\":%s,\"epoch\":%lu}",
             (unsigned long)g_timeNonce, g_timeSynced ? "true" : "false", (unsigned long)getEpochTime());
    g_server.send(200, "application/json", buf);
}

void handleTimePost() {
    g_server.sendHeader("Cache-Control", "no-store");
    DynamicJsonDocument doc(256);
    if (deserializeJson(doc, g_server.arg("plain"))) {
        g_server.send(400, "application/json", "{\"error\":\"Gecersiz istek\"}");
        return;
    }
    const char* pass = doc["pass"] | "";
    if (pass[0] != '\0') {
        if (!authorizeAdmin(pass)) return;               // yanitini kendisi gonderir
    } else if (g_timeSynced) {
        g_server.send(409, "application/json", "{\"error\":\"Saat zaten ayarli; yeniden esitleme icin yonetici sifresi gerekir\"}");
        return;
    }
    uint32_t nonce = doc["nonce"] | 0UL;
    if (nonce == 0 || nonce != g_timeNonce || (millis() - g_timeNonceMs) > 120000UL) {
        g_server.send(403, "application/json", "{\"error\":\"Gecersiz veya suresi dolmus jeton\"}");
        return;
    }
    uint32_t epoch = doc["epoch"] | 0UL;
    if (epoch < TIME_VALID_MIN || epoch > TIME_VALID_MAX) {
        g_server.send(400, "application/json", "{\"error\":\"Gecersiz zaman\"}");
        return;
    }
    g_timeNonce = 0;                                     // tek kullanimlik

    const bool wasSynced = g_timeSynced;
    const uint32_t oldEpoch = wasSynced ? (uint32_t)time(nullptr) : 0;
    struct timeval tv;
    tv.tv_sec  = (time_t)epoch;
    tv.tv_usec = 0;
    settimeofday(&tv, nullptr);
    g_timeSynced = true;

    if (wasSynced) {
        // Saat adim atti: onceki gercek zamanli kayitlar ayni farkla kaydirilir (kayit araligi bozulmasin)
        int32_t delta = (int32_t)epoch - (int32_t)oldEpoch;
        for (size_t i = 0; i < g_historyCount; i++) {
            HistoryRecord& r = const_cast<HistoryRecord&>(histAt(i));
            if (r.timestamp >= 1000000000UL) r.timestamp = (uint32_t)((int32_t)r.timestamp + delta);
        }
    } else {
        backfillTimestamps();                            // acilistan beri-saniye damgalari gercek saate cevrilir
    }
    char buf[56];
    snprintf(buf, sizeof(buf), "Saat telefondan ayarlandi (epoch %lu).", (unsigned long)epoch);
    logMessage(buf);
    g_server.send(200, "application/json", "{\"status\":\"ok\"}");
}

// Rapor vCard QR'i: GET /api/qr?t=<metin> -> {"n":boyut,"d":"0101..."} (qrcode.h, ECC_MEDIUM). Salt-okunur.
void handleQr() {
    g_server.sendHeader("Cache-Control", "no-store");
    String t = g_server.arg("t");
    size_t len = t.length();
    static const uint16_t CAP_M[10] = { 14, 26, 42, 62, 84, 106, 122, 152, 180, 213 };   // ECC_MEDIUM bayt kapasitesi v1..v10
    if (len == 0 || len > CAP_M[9]) {
        g_server.send(413, "application/json", "{\"error\":\"Metin bos veya cok uzun\"}");
        return;
    }
    uint8_t ver = 1;
    while (ver < 10 && len > CAP_M[ver - 1]) ver++;
    constexpr uint8_t QR_MAX_VERSION = 10;
    QRCode qr;
    uint8_t qrData[qrcode_getBufferSize(QR_MAX_VERSION)];
    if (qrcode_initText(&qr, qrData, ver, ECC_MEDIUM, t.c_str()) < 0) {
        g_server.send(500, "application/json", "{\"error\":\"QR olusturulamadi\"}");
        return;
    }
    String out;
    out.reserve((size_t)qr.size * qr.size + 32);
    out += "{\"n\":";
    out += (int)qr.size;
    out += ",\"d\":\"";
    for (uint8_t y = 0; y < qr.size; y++)
        for (uint8_t x = 0; x < qr.size; x++)
            out += qrcode_getModule(&qr, x, y) ? '1' : '0';
    out += "\"}";
    g_server.send(200, "application/json", out);
}

bool isTimeSynced() { return g_timeSynced; }

// UTC epoch; saat senkronu yoksa 0 doner (web ve kalibrasyon bunu "zaman yok" olarak yorumlar)
uint32_t getEpochTime() {
    return g_timeSynced ? (uint32_t)time(nullptr) : 0;
}

// Yerel saat (UTC+3) "SS:DD". Senkron yoksa gecici saat: acilistan itibaren 00:00'dan sayar. String kullanmaz.
void getTimeHM(char* out, size_t n) {
    uint32_t t = g_timeSynced ? ((uint32_t)time(nullptr) + TZ_OFFSET_S) : (uint32_t)(millis() / 1000UL);
    snprintf(out, n, "%02u:%02u", (unsigned)((t % 86400UL) / 3600UL), (unsigned)((t % 3600UL) / 60UL));
}

// Watchdog: loop() WDT_TIMEOUT_S sn icinde donmezse cihaz yeniden baslar
void initWatchdog() {
    esp_task_wdt_config_t cfg;
    cfg.timeout_ms     = WDT_TIMEOUT_S * 1000UL;
    cfg.idle_core_mask = 1;       // ESP32-C3 tek cekirdek: bosta gorevi de izlenir
    cfg.trigger_panic  = true;
    if (esp_task_wdt_reconfigure(&cfg) != ESP_OK) esp_task_wdt_init(&cfg);
    enableLoopWDT();
    char buf[48];
    snprintf(buf, sizeof(buf), "Watchdog aktif (%us)", (unsigned)WDT_TIMEOUT_S);
    logMessage(buf);
}

void logResetReason() {
    const char* r = "Diger";
    switch (esp_reset_reason()) {
        case ESP_RST_POWERON:  r = "Guc acildi"; break;
        case ESP_RST_SW:       r = "Yazilim (restart/OTA)"; break;
        case ESP_RST_PANIC:    r = "COKME (panic)"; break;
        case ESP_RST_INT_WDT:
        case ESP_RST_TASK_WDT:
        case ESP_RST_WDT:      r = "WATCHDOG"; break;
        case ESP_RST_BROWNOUT: r = "Dusuk voltaj (brownout)"; break;
        default: break;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "Acilis nedeni: %s", r);
    logMessage(buf);
}

void logMessage(const char* msg) {
    Serial.printf("[%lu] %s\n", millis(), msg);
}

// ============================================================================
// PROGRAM SONU
// ============================================================================