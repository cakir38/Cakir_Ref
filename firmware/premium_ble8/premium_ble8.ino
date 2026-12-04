/*  ESP32-C3 Super Mini - ÇAKIR REFERANS CIHAZI premium ble8 (BLUETOOTH LE / INTERNETSIZ)
 *  Apple Watch Tarzı Premium UI | ST7789 240x240 IPS TFT | SHT45 | NimBLE
 *  Bu surumun gelistirilmesinde Claude (Anthropic) destegi kullanilmistir.
 *
 *  DONANIM VE PIN HARITASI (ESP32-C3 Super Mini)  -  premium_wifi7 ile AYNI
 *  ---------------------------------------------------------------------------
 *  GPIO   | Baglanti                | Aciklama
 *  ---------------------------------------------------------------------------
 *  GPIO0  | TFT BLK (arka isik)     | PWM ile parlaklik (LEDC)
 *  GPIO1  | TFT DC                  | Data / Command
 *  GPIO2  | TFT RES                 | Ekran reset
 *  GPIO3  | TFT SDA (SPI MOSI)      | SPI veri
 *  GPIO4  | TFT SCL (SPI SCK)       | SPI saat
 *  GPIO5  | SHT45 SDA               | I2C veri
 *  GPIO6  | SHT45 SCL               | I2C saat
 *  GPIO7  | Menu butonu             | Buton ile GND arasi baglanir (INPUT_PULLUP)
 *  GPIO8  | KULLANILMIYOR           | Karttaki mavi LED (strapping pini)
 *  GPIO9  | KULLANILMIYOR           | Karttaki BOOT tusu (strapping pini)
 *  GPIO18 | USB D-                  | Programlama / Serial (USB CDC)
 *  GPIO19 | USB D+                  | Programlama / Serial (USB CDC)
 *  ---------------------------------------------------------------------------
 *
 *  URUN      : premium ble8  (Bluetooth LE surumu; Wi-Fi surumu ayri urundur: premium_wifi7)
 *  VERSIYON  : 8.0.0
 *  YAZAR     : Mehmet ÇAKIR (Claude/Anthropic destegiyle)
 *  TEL       : 0536 328 99 62
 *  TARIH     : 2026
 *
 *  NASIL CALISIR
 *  - Wi-Fi tamamen KAPALI. Cihaz Bluetooth LE ile yayin yapar: ad "CAKIR_REF-XXXX" (XXXX = MAC'in son 2 bayti).
 *  - Telefon uygulamasi (PWA, Android Chrome): https://cakir38.github.io/Cakir_Ref/
 *    Ekrandaki "TELEFON UYGULAMASI" QR'ini okutun, Chrome'da "Uygulamayi yukle" deyin. Sonra internetsiz calisir.
 *  - Iletisim sozlesmesi: depodaki PROTOKOL.md (p1). Servis a1c0e000-5f2b-4d6e-9c1a-0c4b1e5a7f01,
 *    karakteristikler LIVE / HIST / SETT / TIME / CMD / INFO.
 *  - Canli olcum (LIVE) saniyede bir bildirilir. Gecmis (HIST) uygulama isteyince eskiden yeniye gonderilir.
 *  - Ayar yazma (SETT) ve komutlar (CMD: yeniden baslat / gecmisi temizle / fabrika) ESLESMIS baglanti ister:
 *    ilk kayitta telefon eslesme penceresi acar, cihaz ekraninda 6 haneli kod gorunur (her eslesmede rastgele).
 *  - Saat: internet yok; uygulama her baglantida telefonun saatini ve saat dilimini (TIME) gonderir.
 *    Cihaz saati ayarli degilse kabul edilir. Ayarliyken eslesmemis bir telefondan yalnizca kucuk
 *    duzeltmeler (BleConfig::TIME_SYNC_TOLERANCE_S) kabul edilir; buyuk degisiklik icin eslesmis baglanti gerekir.
 *  - Olcum, kalibrasyon, dakika ortalamasi, 30 kayitlik gecmis, ekranlar, parlaklik, buton ve watchdog
 *    mantigi premium_wifi7 ile AYNIDIR (ortak kod). NVS ayar anahtarlari da ayni.
 *
 *  ARDUINO IDE AYARLARI
 *  - Kart: "ESP32C3 Dev Module" (veya Super Mini secenegi), Arduino-ESP32 3.x, "USB CDC On Boot: Enabled"
 *  - Partition Scheme: "Default 4MB with spiffs" yeterli (OTA yok; guncelleme USB ile).
 *  - Kutuphaneler (Kutuphane Yoneticisi): NimBLE-Arduino (h2zero) 2.x, Adafruit GFX, Adafruit ST7735 and ST7789,
 *    Adafruit SHT4x (+ Adafruit BusIO, Adafruit Unified Sensor). QRCode kutuphanesi GEREKMEZ (QR uretici gomulu).
 *  - Tools > Erase All Flash Before Sketch Upload = "Disabled" (aksi halde ayarlar ve eslesmeler silinir).
 *
 *  EKRANLAR (kisa basis: sonraki ekran, uzun basis: oto-donguyu durdur/devam)
 *  Ana (buyuk rakam) > Gostergeler > Grafik > Durum > Telefon uygulamasi QR (yalnizca telefon bagli degilken).
 *  Eslesme sirasinda 6 haneli kod ekrani otomatik acilir.
 *
 *  DEGISIKLIKLER (premium ble8 8.0.0):
 *  - Ilk BLE surumu. premium_wifi7 7.0.1 olcum/ekran kodu temel alindi; Wi-Fi, web sunucu, captive portal,
 *    OTA ve sifre yonetimi cikarildi; yerine PROTOKOL.md p1'e uyan NimBLE GATT sunucusu eklendi.
 *  - Saat dilimi telefondan gelir (TIME), NVS'e kaydedilir; ekrandaki saat buna gore gosterilir.
 *  - Fabrika ayari Bluetooth eslesmelerini de siler.
 */

// ============================================================================
// BOLUM 1: EKRAN KONFIGURASYONU
// ============================================================================

#define EKRAN_ST7789_240

// ============================================================================
// BOLUM 2: KUTUPHANELER
// ============================================================================

// Urun kimligi (ekran, seri log ve BLE INFO karakteristiginde kullanilir)
#define FW_PRODUCT   "premium ble8"
#define FW_ID        "ble8"            // INFO: "ble8|8.0.0|p1" (<= 20 bayt)
#define FW_VERSION   "8.0.0"
#define BLE_PROTO    "p1"

#include <Arduino.h>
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
#include <Preferences.h>
#include <SPI.h>
#include <Adafruit_ST7789.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <cmath>
#include <driver/ledc.h>
#include <NimBLEDevice.h>   // "NimBLE-Arduino" by h2zero (2.x) - kutuphane yoneticisinden kurulmali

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

namespace BleConfig {
    // =====================================================================================
    //  BLUETOOTH AYARLARI - BURADAN DEGISTIRIN
    // =====================================================================================
    constexpr const char* DEVICE_NAME   = "CAKIR_REF";   // Bluetooth adi; uygulama "CAKIR_REF" ile baslayanlari listeler
    constexpr bool        NAME_ADD_MAC  = true;          // true: CAKIR_REF-A1B2 (yan yana birden fazla cihaz ayirt edilir)
    // Telefon uygulamasinin adresi (ekrandaki QR). Depo/kullanici adi degisirse burayi guncelleyin.
    constexpr const char* APP_URL       = "https://cakir38.github.io/Cakir_Ref/";
    // Eslesme kodu: 0 = her eslesmede rastgele 6 hane (ONERILEN). 1..999999 = sabit kod (guvenlik zayiflar).
    constexpr uint32_t    FIXED_PASSKEY = 0;
    constexpr int8_t      TX_POWER_DBM  = 9;             // yayin gucu (dBm). Menzil sorunu yoksa dusurulebilir (orn. 3)
    // Saat ayarliyken ESLESMEMIS telefondan kabul edilen en buyuk saat duzeltmesi (sn). Daha buyugu eslesme ister.
    constexpr uint32_t    TIME_SYNC_TOLERANCE_S = 600;
    constexpr uint32_t    PASSKEY_SCREEN_MS     = 60000; // eslesme kodu ekranda en fazla bu kadar kalir

    static_assert(__builtin_strlen(DEVICE_NAME) >= 1 && __builtin_strlen(DEVICE_NAME) <= (NAME_ADD_MAC ? 24 : 29), "DEVICE_NAME cok uzun (tarama yanitina sigmali)");
    static_assert(__builtin_strlen(APP_URL) >= 8 && __builtin_strlen(APP_URL) <= 100, "APP_URL 8-100 karakter olmali");
    static_assert(FIXED_PASSKEY <= 999999, "FIXED_PASSKEY 0..999999 olmali");
    static_assert(TX_POWER_DBM >= -12 && TX_POWER_DBM <= 20, "TX_POWER_DBM -12..20 olmali");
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

unsigned long g_lastSensorRead = 0, g_lastOledUpdate = 0;
unsigned long g_lastHistoryLog = 0, g_lastShtReconnect = 0;
unsigned long g_lastScreenSwitch = 0;

bool g_sensorDataUpdated = false;

// Ekran yonetimi
enum class ScreenID { SPLASH, MAIN_DIGITAL, DUAL_GAUGE, GRAPH, STATUS, APP_INFO, PAIRING };
ScreenID g_currentScreen = ScreenID::SPLASH;
ScreenID g_lastScreen = ScreenID::SPLASH;
uint8_t  g_screenIndex = 0;

// Hangi ekranlarin normal donguye girecegini belirleyen bitmask (uygulamadan secilebilir)
// bit0=MAIN_DIGITAL, bit1=DUAL_GAUGE, bit2=GRAPH, bit3=STATUS
constexpr uint8_t SCREEN_MASK_MAIN   = 0x01;
constexpr uint8_t SCREEN_MASK_GAUGE  = 0x02;
constexpr uint8_t SCREEN_MASK_GRAPH  = 0x04;
constexpr uint8_t SCREEN_MASK_STATUS = 0x08;
constexpr uint8_t SCREEN_MASK_ALL    = 0x0F;
uint8_t g_screenEnabledMask = SCREEN_MASK_ALL;
uint8_t g_brightness = 100;            // ekran parlakligi (%10-%100), uygulamadan ayarlanir

// Saat dilimi: telefon TIME yazarken gonderir (dakika), NVS'e kaydedilir. Varsayilan Turkiye UTC+3.
int32_t g_tzOffsetS = 10800;

// Ertelenmis yeniden baslatma (BLE yazma yaniti gidebilsin diye hemen yapilmaz)
bool g_restartPending = false;
unsigned long g_restartAtMs = 0;
uint32_t g_historySeq = 0;   // her yeni gecmis kaydinda artar (grafik sadece o zaman yeniden cizilir)

// Uygulama QR ekraninin dongudeki bekleme suresi (QR taranabilsin diye normal ekranlardan uzun)
constexpr unsigned long INFO_CYCLE_MS = 9000UL;

// Fiziksel buton durumu
bool g_autoCyclePaused = false;
bool g_buttonLastReading = HIGH;
bool g_buttonStableState = HIGH;
unsigned long g_buttonLastDebounceTime = 0;
unsigned long g_buttonPressStartTime = 0;
bool g_buttonLongPressHandled = false;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 30;
constexpr unsigned long BUTTON_LONGPRESS_MS = 1000;

// ---- Bluetooth durumu: NimBLE gorevinde (callback) yazilir, loop() okur ----
// Callback'ler yalnizca veriyi kopyalayip bayrak kaldirir; tum isler (NVS, ekran, gecmis) loop()'ta yapilir.
char              g_bleName[32]   = "CAKIR_REF";
bool              g_bleOk         = false;     // NimBLE baslatildi
volatile bool     g_bleConnected  = false;
volatile bool     g_bleSecure     = false;     // baglanti sifreli + dogrulanmis (eslesmis telefon)
volatile uint32_t g_passkey       = 0;
volatile uint32_t g_passkeySeq    = 0;         // her yeni eslesme kodunda artar (ekran yeniden cizilir)
volatile bool     g_passkeyShow   = false;
volatile unsigned long g_passkeyAtMs = 0;
volatile bool     g_bleEventLog   = false;     // baglandi/koptu/eslesti bilgisini loop() seri porta yazar
volatile uint8_t  g_bleLastEvent  = 0;         // 1 baglandi, 2 koptu, 3 eslesti, 4 eslesme basarisiz
portMUX_TYPE      g_bleMux        = portMUX_INITIALIZER_UNLOCKED;
volatile bool     g_settPending   = false;
uint8_t           g_settBuf[16];
volatile uint8_t  g_settLen       = 0;
volatile bool     g_timePending   = false;
uint8_t           g_timeBuf[6];
volatile uint8_t  g_timeLen       = 0;
volatile bool     g_timeSecure    = false;
volatile uint8_t  g_cmdPending    = 0;
volatile bool     g_histReq       = false;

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
// --- Saat: internet yok; telefon saati BLE TIME karakteristigiyle gelir ---
constexpr uint32_t TIME_VALID_MIN = 1700000000UL;   // Kasim 2023 sonrasi
constexpr uint32_t TIME_VALID_MAX = 4102444800UL;   // 2100 oncesi
bool g_timeSynced  = false;
constexpr uint32_t WDT_TIMEOUT_S = 30;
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
// BOLUM 7-8: FONKSIYON PROTOTIPLERI
// ============================================================================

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
void logMessage(const char* msg);
uint32_t getEpochTime();
bool isTimeSynced();
void initWatchdog();
void logResetReason();
void getTimeHM(char* out, size_t n);
void advanceScreen();
void applyBrightness();

// ST7789 Apple Watch tarzi ekran fonksiyonlari
void drawSplashScreen();
void splashStatus(const char* msg, uint16_t color);
void splashProgress(float outer, float mid, float inner, const char* msg, uint16_t color);
void drawMainDigital(bool fullRedraw);
void drawDualGauge(bool fullRedraw);
void drawGraphScreen(bool fullRedraw);
void drawStatusScreen(bool fullRedraw);
void drawAppInfoScreen(bool fullRedraw);
void drawPairingScreen(bool fullRedraw);
void drawStatusBar(bool force);
void drawBtIcon(int16_t x, int16_t y, uint16_t color);

void drawCenteredText(const char* text, int16_t y, uint16_t color, uint8_t size);
void drawCenteredNumber(float value, int16_t y, uint16_t color, uint8_t size);
void updateScreen();
void handleButton();

// Bluetooth
bool initBLE();
void serviceBLE(unsigned long now);
void bleUpdateLive();
void bleRefreshSett();
void serviceRestart(unsigned long now);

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
    logMessage("CAKIR REFERANS CIHAZI " FW_PRODUCT " v" FW_VERSION " (BLUETOOTH LE)");
    logMessage("Apple Watch UI | ST7789 IPS | SHT45 | NimBLE");
    logMessage("Claude/Anthropic destegiyle gelistirildi");
    logMessage("========================================");
    logResetReason();

    pinMode(Hardware::TFT_BL, OUTPUT);
    digitalWrite(Hardware::TFT_BL, LOW);
    pinMode(Hardware::TFT_DC, OUTPUT);
    digitalWrite(Hardware::TFT_DC, HIGH);
    pinMode(Hardware::TFT_RES, OUTPUT);
    digitalWrite(Hardware::TFT_RES, HIGH);
    pinMode(Hardware::BUTTON_PIN, INPUT_PULLUP);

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
        splashProgress(0.70f, 0.50f, 0.30f, "Bluetooth baslatiliyor...", CZ_ICE_BLUE);
    }

    g_bleOk = initBLE();
    if (displayOk) {
        if (g_bleOk) splashProgress(1.0f, 0.78f, 0.56f, "Bluetooth hazir", CZ_EMERALD);
        else         splashProgress(1.0f, 0.78f, 0.56f, "Bluetooth HATA", CZ_RED);
        delay(400);               // son durum bir an gorunsun
    }
    g_lastScreenSwitch = bootMs;  // splash suresi acilistan itibaren sayilir
    logMessage("Setup tamamlandi.");
    initWatchdog();
}

// ============================================================================
// BOLUM 10: LOOP
// ============================================================================

void loop() {
    unsigned long currentMillis = millis();
    handleButton();

    if ((currentMillis - g_lastSensorRead) >= g_intervals.sensorReadMs) {
        g_lastSensorRead = currentMillis;
        readSensors();
        g_sensorDataUpdated = true;
    }

    processMinuteAverage();
    serviceBLE(currentMillis);     // gelen yazmalar, canli bildirim, gecmis gonderimi

    // Eslesme kodu beklemeden ekrana gelsin (ekran yenileme araligi uzun ayarlanmis olsa bile)
    bool pairNow = g_passkeyShow && g_currentScreen != ScreenID::PAIRING;
    if (pairNow || (currentMillis - g_lastOledUpdate) >= g_intervals.oledRefreshMs) {
        g_lastOledUpdate = currentMillis;
        updateScreen();
    }
    serviceRestart(currentMillis);
    delay(1);   // CPU'yu bos birak; zamanlamalar millis() tabanli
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

// Bluetooth simgesi (genislik 9, yukseklik 16; x,y = sol ust)
void drawBtIcon(int16_t x, int16_t y, uint16_t color) {
    const int16_t cx = x + 4;
    g_display.drawFastVLine(cx, y, 17, color);
    g_display.drawLine(cx, y, cx + 4, y + 4, color);
    g_display.drawLine(cx + 4, y + 4, cx - 4, y + 12, color);
    g_display.drawLine(cx, y + 16, cx + 4, y + 12, color);
    g_display.drawLine(cx + 4, y + 12, cx - 4, y + 4, color);
    g_display.drawFastVLine(cx + 1, y + 1, 15, color);   // kalinlik
}

// Bluetooth durumuna gore renk: eslesmis = yesil, bagli = buz mavisi, yayinda = gri, hata = kirmizi
uint16_t bleStateColor(int16_t key) {
    switch (key) {
        case 3:  return CZ_EMERALD;
        case 2:  return CZ_ICE_BLUE;
        case 1:  return CZ_GRAY;
        default: return CZ_RED;
    }
}
int16_t bleStateKey() {
    if (!g_bleOk) return 0;
    if (!g_bleConnected) return 1;
    return g_bleSecure ? 3 : 2;
}

void drawStatusBar(bool force) {
    // Saat / Bluetooth / durum noktasi ayri ayri cizilir ve sadece degistiginde guncellenir (titreme yok).
    static char    lastTime[8] = "";
    static int16_t lastBtKey   = -1;
    static int16_t lastDotKey  = -1;

    if (force) {
        g_display.fillRect(0, 0, 240, 24, CZ_DARK_NAVY);
        g_display.drawFastHLine(0, 24, 240, CZ_DARK_GRAY);
        lastTime[0] = '\0';
        lastBtKey   = -1;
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

    // --- Bluetooth ---
    int16_t btKey = bleStateKey();
    if (btKey != lastBtKey) {
        lastBtKey = btKey;
        g_display.fillRect(140, 0, 80, 24, CZ_DARK_NAVY);
        drawBtIcon(150, 4, bleStateColor(btKey));
        if (btKey >= 2) {                      // telefon bagli: simgenin yaninda kucuk nokta
            g_display.fillCircle(166, 12, 2, bleStateColor(btKey));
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
// Acilis adimlarina (ekran, sensor, Bluetooth, hazir) gore halkalar dolar; altta durum yazisi gorunur.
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
        g_display.setCursor(160, 228);   // 12 karakter x 6 px = 72 px -> sag kenara hizali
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
    static int16_t cMode = -1, cSensor = -1, cHist = -1;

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

    // --- BLUETOOTH KUTUSU: cihaz adi + baglanti durumu ---
    int16_t mode = bleStateKey();
    bool btChanged = fullRedraw || mode != cMode;
    if (btChanged) {
        cMode = mode;
        g_display.fillRoundRect(10, 44, 220, 64, 8, CZ_DARK_NAVY);
        g_display.drawRoundRect(10, 44, 220, 64, 8, CZ_DARK_GRAY);
        const uint16_t col = bleStateColor(mode);
        // Satir 1: Bluetooth adi (sagda simge)
        drawFittedText(g_bleName, 20, 68, 166, CZ_WHITE);
        drawBtIcon(206, 52, col);
        // Satir 2: baglanti durumu
        const char* st = (mode == 3) ? "Bagli (eslesmis)" : (mode == 2) ? "Telefon bagli" : (mode == 1) ? "Yayinda, bekliyor" : "Bluetooth HATA";
        drawFittedText(st, 20, 96, 196, col);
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

// Uygulama QR'i icin surum secimi (ECC_MEDIUM bayt kapasitesi v1..v6)
static uint8_t qrVersionFor(size_t len) {
    static const uint8_t CAP_M[6] = { 14, 26, 42, 62, 84, 106 };
    for (uint8_t v = 1; v <= 6; v++) if (len <= CAP_M[v - 1]) return v;
    return 0;
}

// TELEFON UYGULAMASI: PWA adresinin QR'i + Bluetooth adi. Telefon bagli degilken donguye girer.
void drawAppInfoScreen(bool fullRedraw) {
    static int16_t s_infoY = 180;
    static int16_t s_lastKey = -1;
    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        drawCenteredText("TELEFON UYGULAMASI", 6, CZ_WHITE, 2);

        const char* url = BleConfig::APP_URL;
        const uint8_t ver = qrVersionFor(strlen(url));
        constexpr uint8_t QR_MAX_VERSION = 6;
        QRCode qrcode;
        uint8_t qrData[qrcode_getBufferSize(QR_MAX_VERSION)];
        int16_t boxY = 26, boxSize = 100;
        if (ver >= 1 && qrcode_initText(&qrcode, qrData, ver < 3 ? 3 : ver, ECC_MEDIUM, url) >= 0) {
            const int16_t PX    = (qrcode.size <= 29) ? 4 : 3;   // v3: 4 px/modul, v4-6: 3 px/modul
            const int16_t QUIET = 4 * PX;                        // QR standardi: en az 4 modul sessiz bolge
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
        s_infoY = boxY + boxSize + 6;
        drawCenteredText(g_bleName, s_infoY, CZ_AMBER, 2);
        s_lastKey = -1;
    }
    // Dinamik satir: baglanti durumu
    int16_t key = bleStateKey();
    if (key != s_lastKey) {
        s_lastKey = key;
        g_display.fillRect(0, s_infoY + 20, 240, 14, CZ_BLACK);
        if (key >= 2)      drawCenteredText("Telefon bagli", s_infoY + 22, CZ_EMERALD, 1);
        else if (key == 1) drawCenteredText("Okutun > Chrome > Uygulamayi yukle", s_infoY + 22, CZ_GRAY, 1);
        else               drawCenteredText("Bluetooth baslatilamadi", s_infoY + 22, CZ_RED, 1);
    }
}

// ESLESME KODU: telefon eslesme isteyince otomatik acilir, eslesme bitince eski ekrana donulur
void drawPairingScreen(bool fullRedraw) {
    static uint32_t s_lastSec = 0xFFFFFFFF;
    if (fullRedraw) {
        g_display.fillScreen(CZ_BLACK);
        drawBtIcon(115, 14, CZ_ICE_BLUE);
        drawCenteredText("ESLESME KODU", 44, CZ_WHITE, 2);
        char code[8];
        snprintf(code, sizeof(code), "%06lu", (unsigned long)(g_passkey % 1000000UL));
        char shown[9];                                        // "123 456" okunakli olsun
        snprintf(shown, sizeof(shown), "%.3s %.3s", code, code + 3);
        int16_t w = fontTextWidth(&FreeSansBold24pt7b, shown);
        drawFontText(&FreeSansBold24pt7b, shown, (240 - w) / 2, 124, CZ_AMBER);
        drawCenteredText("Telefonda acilan pencereye", 150, CZ_GRAY, 1);
        drawCenteredText("bu 6 haneli kodu girin", 164, CZ_GRAY, 1);
        drawCenteredText(g_bleName, 196, CZ_ICE_BLUE, 1);
        s_lastSec = 0xFFFFFFFF;
    }
    // Kalan sure
    unsigned long el = millis() - g_passkeyAtMs;
    uint32_t left = (el >= BleConfig::PASSKEY_SCREEN_MS) ? 0 : (uint32_t)((BleConfig::PASSKEY_SCREEN_MS - el + 999) / 1000);
    if (left != s_lastSec) {
        s_lastSec = left;
        char b[16];
        snprintf(b, sizeof(b), "%lu sn", (unsigned long)left);
        g_display.fillRect(0, 214, 240, 12, CZ_BLACK);
        drawCenteredText(b, 216, CZ_DARK_GRAY, 1);
    }
}

void advanceScreen() {
    // Dongu: 0..3 = uygulamadan secilebilen ekranlar, 4 = uygulama QR'i (yalnizca telefon bagli degilken)
    uint8_t tries = 0;
    bool skip;
    do {
        g_screenIndex = (g_screenIndex + 1) % 5;
        tries++;
        skip = (g_screenIndex < 4) ? !((g_screenEnabledMask >> g_screenIndex) & 0x01)
                                   : (bool)g_bleConnected;
    } while (skip && tries < 5);
    switch (g_screenIndex) {
        case 0: g_currentScreen = ScreenID::MAIN_DIGITAL; break;
        case 1: g_currentScreen = ScreenID::DUAL_GAUGE; break;
        case 2: g_currentScreen = ScreenID::GRAPH; break;
        case 3: g_currentScreen = ScreenID::STATUS; break;
        default: g_currentScreen = ScreenID::APP_INFO; break;
    }
}

void updateScreen() {
    unsigned long currentMillis = millis();
    static ScreenID s_beforePair = ScreenID::MAIN_DIGITAL;
    static uint32_t s_pairSeq = 0;

    // Eslesme kodu ekrani her seyin onune gecer
    bool wantPair = g_passkeyShow && (currentMillis - g_passkeyAtMs) < BleConfig::PASSKEY_SCREEN_MS;
    if (wantPair && g_currentScreen != ScreenID::PAIRING) {
        if (g_currentScreen != ScreenID::SPLASH) s_beforePair = g_currentScreen;
        else { g_screenIndex = 0; s_beforePair = ScreenID::MAIN_DIGITAL; }
        g_currentScreen = ScreenID::PAIRING;
        s_pairSeq = g_passkeySeq;
    } else if (!wantPair && g_currentScreen == ScreenID::PAIRING) {
        g_passkeyShow = false;
        g_currentScreen = s_beforePair;
        g_lastScreenSwitch = currentMillis;
    }

    if (g_currentScreen == ScreenID::SPLASH) {
        if ((currentMillis - g_lastScreenSwitch) > ((unsigned long)g_params.startupDurationSec * 1000UL)) {
            g_screenIndex = 4;                        // acilista once uygulama QR'i (telefon bagli degilse)
            g_currentScreen = ScreenID::APP_INFO;
            if (g_bleConnected) advanceScreen();
            g_lastScreenSwitch = currentMillis;
        }
    } else if (g_currentScreen != ScreenID::PAIRING && !g_autoCyclePaused) {
        unsigned long dwell = (g_currentScreen == ScreenID::APP_INFO)
                                  ? INFO_CYCLE_MS
                                  : ((unsigned long)g_params.screenCycleSec * 1000UL);
        if ((currentMillis - g_lastScreenSwitch) > dwell) {
            advanceScreen();
            g_lastScreenSwitch = currentMillis;
        }
    }

    bool pairNew = (g_currentScreen == ScreenID::PAIRING && s_pairSeq != g_passkeySeq);
    bool needsTick = (g_currentScreen == ScreenID::APP_INFO || g_currentScreen == ScreenID::PAIRING);

    if (g_sensorDataUpdated || g_currentScreen != g_lastScreen || needsTick || pairNew) {
        bool fullRedraw = (g_currentScreen != g_lastScreen) || pairNew;
        if (pairNew) s_pairSeq = g_passkeySeq;
        g_sensorDataUpdated = false;
        switch (g_currentScreen) {
            case ScreenID::SPLASH:       if (fullRedraw) drawSplashScreen(); break;
            case ScreenID::MAIN_DIGITAL: drawMainDigital(fullRedraw); break;
            case ScreenID::DUAL_GAUGE:   drawDualGauge(fullRedraw); break;
            case ScreenID::GRAPH:        drawGraphScreen(fullRedraw); break;
            case ScreenID::STATUS:       drawStatusScreen(fullRedraw); break;
            case ScreenID::APP_INFO:     drawAppInfoScreen(fullRedraw); break;
            case ScreenID::PAIRING:      drawPairingScreen(fullRedraw); break;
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
// BOLUM 13: BLUETOOTH LE (NimBLE) - PROTOKOL.md surum p1
// ============================================================================
// Tum cok baytli sayilar little-endian. Ayrintilar icin depodaki PROTOKOL.md'ye bakin.

#define CZ_BLE_UUID(n) "a1c0e00" #n "-5f2b-4d6e-9c1a-0c4b1e5a7f01"
static const char* const BLE_SVC_UUID = CZ_BLE_UUID(0);

NimBLEServer*         g_bleServer = nullptr;
NimBLECharacteristic* g_chLive = nullptr;
NimBLECharacteristic* g_chHist = nullptr;
NimBLECharacteristic* g_chSett = nullptr;
NimBLECharacteristic* g_chTime = nullptr;
NimBLECharacteristic* g_chCmd  = nullptr;
NimBLECharacteristic* g_chInfo = nullptr;

// ---- BLE-PACK-BEGIN: bayt kodlama (cihazdan bagimsiz; masaustunde de derlenip test edilir) ----
static inline void czPut16(uint8_t* p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static inline void czPut32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
static inline uint16_t czGet16(const uint8_t* p) { return (uint16_t)(p[0] | ((uint16_t)p[1] << 8)); }
static inline uint32_t czGet32(const uint8_t* p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

// deger x 100 -> int16 (gecersizse 0x8000)
static int16_t czTempX100(float v) {
    if (isnan(v) || isinf(v)) return INT16_MIN;
    long r = lroundf(v * 100.0f);
    if (r < -32767) r = -32767;
    if (r >  32767) r =  32767;
    return (int16_t)r;
}
// nem x 100 -> uint16 0..10000 (gecersizse 0xFFFF)
static uint16_t czHumX100(float v) {
    if (isnan(v) || isinf(v)) return 0xFFFF;
    long r = lroundf(v * 100.0f);
    if (r < 0) r = 0;
    if (r > 10000) r = 10000;
    return (uint16_t)r;
}

// LIVE (10 bayt)
static void czPackLive(uint8_t* o, float temp, float hum, bool sensor, bool stable, bool synced, uint8_t histCount, uint32_t epoch) {
    czPut16(o, (uint16_t)czTempX100(sensor ? temp : NAN));
    czPut16(o + 2, czHumX100(sensor ? hum : NAN));
    o[4] = (uint8_t)((sensor ? 0x01 : 0) | (stable ? 0x02 : 0) | (synced ? 0x04 : 0));
    o[5] = histCount;
    czPut32(o + 6, epoch);
}

// HIST bildirimi (12 bayt)
static void czPackHist(uint8_t* o, uint8_t idx, uint8_t total, uint32_t ts, float temp, float hum, uint8_t quality, uint8_t samples) {
    o[0] = idx;
    o[1] = total;
    czPut32(o + 2, ts);
    czPut16(o + 6, (uint16_t)czTempX100(temp));
    czPut16(o + 8, czHumX100(hum));
    o[10] = quality;
    o[11] = samples;
}

struct CzSett {
    float    tempOff, humOff;
    uint16_t sensMs, oledMs;
    uint32_t histMs;
    uint8_t  bright, mask;
};

// SETT (16 bayt)
static void czPackSett(uint8_t* o, const CzSett& s) {
    czPut16(o,      (uint16_t)czTempX100(s.tempOff));
    czPut16(o + 2,  (uint16_t)czTempX100(s.humOff));
    czPut16(o + 4,  s.sensMs);
    czPut16(o + 6,  s.oledMs);
    czPut32(o + 8,  s.histMs);
    o[12] = s.bright;
    o[13] = s.mask;
    czPut16(o + 14, 0);
}

static inline long czClamp(long v, long lo, long hi) { return v < lo ? lo : (v > hi ? hi : v); }

// SETT cozumleme + PROTOKOL.md araliklarina sikistirma. Maske 0 ise eski maske korunur.
static bool czParseSett(const uint8_t* b, size_t n, const CzSett& cur, CzSett& out) {
    if (n < 14) return false;
    long t  = (int16_t)czGet16(b);
    long h  = (int16_t)czGet16(b + 2);
    long se = czGet16(b + 4);
    long ol = czGet16(b + 6);
    long hi = (long)czGet32(b + 8);
    long br = b[12];
    uint8_t mk = b[13] & 0x0F;
    t  = czClamp(t,  -500,  500);
    h  = czClamp(h,  -1000, 1000);
    se = czClamp(se, 250,   60000);
    ol = czClamp(ol, 100,   5000);
    hi = (czGet32(b + 8) > 3600000UL) ? 3600000L : czClamp(hi, 5000, 3600000L);
    br = czClamp(br, 10,    100);
    out.tempOff = t / 100.0f;
    out.humOff  = h / 100.0f;
    out.sensMs  = (uint16_t)se;
    out.oledMs  = (uint16_t)ol;
    out.histMs  = (uint32_t)hi;
    out.bright  = (uint8_t)br;
    out.mask    = mk ? mk : cur.mask;
    return true;
}
// ---- BLE-PACK-END ----

static CzSett czCurrentSett() {
    CzSett s;
    s.tempOff = g_calibration.tempOffset;
    s.humOff  = g_calibration.humOffset;
    s.sensMs  = g_intervals.sensorReadMs;
    s.oledMs  = g_intervals.oledRefreshMs;
    s.histMs  = g_intervals.historyLogMs;
    s.bright  = g_brightness;
    s.mask    = g_screenEnabledMask;
    return s;
}

// ---- NimBLE geri cagirmalari (NimBLE gorevinde calisir: kisa tutulur, bloklamaz) ----
class CzServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* s, NimBLEConnInfo& ci) override {
        (void)s;
        g_bleConnected = true;
        g_bleSecure    = ci.isEncrypted() && ci.isAuthenticated();
        g_bleLastEvent = 1; g_bleEventLog = true;
    }
    void onDisconnect(NimBLEServer* s, NimBLEConnInfo& ci, int reason) override {
        (void)s; (void)ci; (void)reason;
        g_bleConnected = (NimBLEDevice::getServer()->getConnectedCount() > 0);
        g_bleSecure    = false;
        g_passkeyShow  = false;
        g_bleLastEvent = 2; g_bleEventLog = true;
    }
    uint32_t onPassKeyDisplay() override {
        uint32_t pk = BleConfig::FIXED_PASSKEY ? BleConfig::FIXED_PASSKEY : (esp_random() % 1000000UL);
        g_passkey     = pk;
        g_passkeyAtMs = millis();
        g_passkeySeq  = g_passkeySeq + 1;
        g_passkeyShow = true;
        return pk;
    }
    void onAuthenticationComplete(NimBLEConnInfo& ci) override {
        bool ok = ci.isEncrypted() && ci.isAuthenticated();
        g_bleSecure   = ok;
        g_passkeyShow = false;
        g_bleLastEvent = ok ? 3 : 4; g_bleEventLog = true;
    }
};

class CzCharCallbacks : public NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic* c, NimBLEConnInfo& ci) override {
        NimBLEAttValue v = c->getValue();
        const uint8_t* d = v.data();
        const size_t   n = v.size();
        const bool secure = ci.isEncrypted() && ci.isAuthenticated();
        if (c == g_chHist) {
            if (n >= 1 && d[0] == 0x01) g_histReq = true;
        } else if (c == g_chSett) {
            if (!secure) return;                      // yigin zaten reddeder; ek guvenlik
            portENTER_CRITICAL(&g_bleMux);
            g_settLen = (uint8_t)(n > sizeof(g_settBuf) ? sizeof(g_settBuf) : n);
            memcpy(g_settBuf, d, g_settLen);
            g_settPending = true;
            portEXIT_CRITICAL(&g_bleMux);
        } else if (c == g_chTime) {
            portENTER_CRITICAL(&g_bleMux);
            g_timeLen = (uint8_t)(n > sizeof(g_timeBuf) ? sizeof(g_timeBuf) : n);
            memcpy(g_timeBuf, d, g_timeLen);
            g_timeSecure  = secure;
            g_timePending = true;
            portEXIT_CRITICAL(&g_bleMux);
        } else if (c == g_chCmd) {
            if (!secure || n < 1) return;
            if (d[0] >= 1 && d[0] <= 3) g_cmdPending = d[0];
        }
    }
};

CzServerCallbacks g_srvCb;
CzCharCallbacks   g_chrCb;

bool initBLE() {
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_BT);
    if (BleConfig::NAME_ADD_MAC) snprintf(g_bleName, sizeof(g_bleName), "%s-%02X%02X", BleConfig::DEVICE_NAME, mac[4], mac[5]);
    else                         snprintf(g_bleName, sizeof(g_bleName), "%s", BleConfig::DEVICE_NAME);

    if (!NimBLEDevice::init(g_bleName)) {
        logMessage("HATA: NimBLE baslatilamadi!");
        return false;
    }
    NimBLEDevice::setPower(BleConfig::TX_POWER_DBM);
    NimBLEDevice::setSecurityAuth(true, true, true);              // bonding + MITM + Secure Connections
    NimBLEDevice::setSecurityIOCap(BLE_HS_IO_DISPLAY_ONLY);       // cihaz kodu gosterir, telefon girer

    g_bleServer = NimBLEDevice::createServer();
    g_bleServer->setCallbacks(&g_srvCb, false);
    g_bleServer->advertiseOnDisconnect(true);

    NimBLEService* svc = g_bleServer->createService(BLE_SVC_UUID);
    g_chLive = svc->createCharacteristic(CZ_BLE_UUID(1), NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);
    g_chHist = svc->createCharacteristic(CZ_BLE_UUID(2), NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::NOTIFY);
    g_chSett = svc->createCharacteristic(CZ_BLE_UUID(3), NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE |
                                                         NIMBLE_PROPERTY::WRITE_ENC | NIMBLE_PROPERTY::WRITE_AUTHEN);
    g_chTime = svc->createCharacteristic(CZ_BLE_UUID(4), NIMBLE_PROPERTY::WRITE);
    g_chCmd  = svc->createCharacteristic(CZ_BLE_UUID(5), NIMBLE_PROPERTY::WRITE |
                                                         NIMBLE_PROPERTY::WRITE_ENC | NIMBLE_PROPERTY::WRITE_AUTHEN);
    g_chInfo = svc->createCharacteristic(CZ_BLE_UUID(6), NIMBLE_PROPERTY::READ);
    g_chHist->setCallbacks(&g_chrCb);
    g_chSett->setCallbacks(&g_chrCb);
    g_chTime->setCallbacks(&g_chrCb);
    g_chCmd->setCallbacks(&g_chrCb);

    static const char INFO[] = FW_ID "|" FW_VERSION "|" BLE_PROTO;
    static_assert(sizeof(INFO) - 1 <= 20, "INFO 20 bayti asmamali");
    g_chInfo->setValue((const uint8_t*)INFO, sizeof(INFO) - 1);
    bleRefreshSett();
    bleUpdateLive();

    NimBLEAdvertising* adv = NimBLEDevice::getAdvertising();
    adv->enableScanResponse(true);            // ad tarama yanitinda (128-bit UUID reklam paketine sigsin)
    adv->addServiceUUID(BLE_SVC_UUID);
    adv->setName(g_bleName);
    if (!adv->start()) {
        logMessage("HATA: BLE yayini baslatilamadi!");
        return false;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "BLE yayinda: %s", g_bleName);
    logMessage(buf);
    return true;
}

// SETT karakteristiginin okunan degerini guncel ayarlara esitler
void bleRefreshSett() {
    if (!g_chSett) return;
    uint8_t b[16];
    czPackSett(b, czCurrentSett());
    g_chSett->setValue(b, sizeof(b));
}

// LIVE degerini gunceller (okuma icin); bagliysa bildirir
void bleUpdateLive() {
    if (!g_chLive) return;
    uint8_t b[10];
    czPackLive(b, g_calibratedTemp, g_calibratedHum, g_sensorConnected, g_isStabilized, g_timeSynced,
               (uint8_t)g_historyCount, getEpochTime());
    g_chLive->setValue(b, sizeof(b));
    if (g_bleConnected) g_chLive->notify();
}

static void bleApplySettings(const uint8_t* b, size_t n) {
    CzSett cur = czCurrentSett(), s;
    if (!czParseSett(b, n, cur, s)) {
        logMessage("BLE: ayar verisi kisa, yok sayildi.");
        bleRefreshSett();
        return;
    }
    bool calChanged = fabsf(s.tempOff - cur.tempOff) > 0.0001f || fabsf(s.humOff - cur.humOff) > 0.0001f;
    g_calibration.tempOffset    = s.tempOff;
    g_calibration.humOffset     = s.humOff;
    g_intervals.sensorReadMs    = s.sensMs;
    g_intervals.oledRefreshMs   = s.oledMs;
    g_intervals.historyLogMs    = s.histMs;
    g_screenEnabledMask         = s.mask;
    if (s.bright != g_brightness) { g_brightness = s.bright; applyBrightness(); }
    // Kalibrasyon tarihi sadece ofset gercekten degistiyse ve saat gecerliyse guncellenir
    if (calChanged && getEpochTime() != 0) g_calibration.lastCalTime = getEpochTime();
    applyCalibration();
    saveAllSettings();
    bleRefreshSett();
    g_sensorDataUpdated = true;
    logMessage("BLE: ayarlar uygulandi ve kaydedildi.");
}

static void bleApplyTime(const uint8_t* b, size_t n, bool secure) {
    if (n < 4) return;
    uint32_t epoch = czGet32(b);
    if (epoch < TIME_VALID_MIN || epoch > TIME_VALID_MAX) {
        logMessage("BLE: gecersiz zaman, yok sayildi.");
        return;
    }
    const bool wasSynced = g_timeSynced;
    const uint32_t oldEpoch = wasSynced ? (uint32_t)time(nullptr) : 0;
    if (wasSynced && !secure) {
        uint32_t diff = (epoch > oldEpoch) ? (epoch - oldEpoch) : (oldEpoch - epoch);
        if (diff > BleConfig::TIME_SYNC_TOLERANCE_S) {
            logMessage("BLE: saat zaten ayarli; buyuk degisiklik icin eslesmis baglanti gerekir (yok sayildi).");
            return;
        }
    }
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
        backfillTimestamps();                    // acilistan beri-saniye damgalari gercek saate cevrilir
    }

    if (n >= 6) {                                 // saat dilimi (dakika): -12:00 .. +14:00
        int16_t tz = (int16_t)czGet16(b + 4);
        if (tz >= -720 && tz <= 840 && (int32_t)tz * 60 != g_tzOffsetS) {
            g_tzOffsetS = (int32_t)tz * 60;
            g_prefs.begin("params", false);
            g_prefs.putShort("tzMin", tz);
            g_prefs.end();
        }
    }
    g_sensorDataUpdated = true;
    char buf[72];
    snprintf(buf, sizeof(buf), "Saat telefondan ayarlandi (epoch %lu, dilim %+ld dk).", (unsigned long)epoch, (long)(g_tzOffsetS / 60));
    logMessage(buf);
}

static void bleClearHistory() {
    g_historyIndex = 0;
    g_historyCount = 0;
    g_historySeq++;
    g_lastHistoryLog = millis();
    g_sensorDataUpdated = true;
    logMessage("BLE: gecmis temizlendi.");
}

// Gecmis gonderimi: istek aninda kayitlar paketlenir (gonderim sirasinda yeni kayit gelse de tutarli kalir),
// sonra ~20 ms arayla birer bildirim (NimBLE gorevini bloklamadan).
static uint8_t       s_histPkt[MAX_HISTORY][12];
static uint8_t       s_histTotal = 0, s_histNext = 0, s_histFail = 0;
static bool          s_histSending = false;
static unsigned long s_histLastMs = 0;

static void bleStartHistory() {
    uint8_t total = (uint8_t)g_historyCount;
    if (total == 0) {
        memset(s_histPkt[0], 0, 12);               // bos gecmis: idx=0, total=0 tek bildirim
        s_histTotal = 1;
    } else {
        for (uint8_t i = 0; i < total; i++) {
            const HistoryRecord& r = histAt(i);
            czPackHist(s_histPkt[i], i, total, r.timestamp, r.temperature, r.humidity, r.qualityFlag, r.sampleCount);
        }
        s_histTotal = total;
    }
    s_histNext = 0;
    s_histFail = 0;
    s_histSending = true;
    s_histLastMs = 0;
}

void serviceBLE(unsigned long now) {
    if (!g_bleOk) return;

    if (g_bleEventLog) {
        g_bleEventLog = false;
        switch (g_bleLastEvent) {
            case 1: logMessage("BLE: telefon baglandi."); break;
            case 2: logMessage("BLE: baglanti koptu, yeniden yayinda."); break;
            case 3: logMessage("BLE: eslesme/sifreleme tamam."); break;
            case 4: logMessage("BLE: eslesme BASARISIZ."); break;
            default: break;
        }
        g_sensorDataUpdated = true;               // durum cubugu/ekranlar guncellensin
    }

    // --- Gelen yazmalar ---
    if (g_settPending) {
        uint8_t b[16]; uint8_t n;
        portENTER_CRITICAL(&g_bleMux);
        n = g_settLen; memcpy(b, g_settBuf, n); g_settPending = false;
        portEXIT_CRITICAL(&g_bleMux);
        bleApplySettings(b, n);
    }
    if (g_timePending) {
        uint8_t b[6]; uint8_t n; bool sec;
        portENTER_CRITICAL(&g_bleMux);
        n = g_timeLen; memcpy(b, g_timeBuf, n); sec = g_timeSecure; g_timePending = false;
        portEXIT_CRITICAL(&g_bleMux);
        bleApplyTime(b, n, sec);
    }
    if (g_cmdPending) {
        uint8_t cmd = g_cmdPending;
        g_cmdPending = 0;
        if (cmd == 1) {
            logMessage("BLE: yeniden baslatma komutu.");
            g_restartPending = true;
            g_restartAtMs = now + 600UL;
        } else if (cmd == 2) {
            bleClearHistory();
            bleUpdateLive();
        } else if (cmd == 3) {
            logMessage("BLE: fabrika ayari komutu.");
            factoryReset();
            NimBLEDevice::deleteAllBonds();
            g_restartPending = true;
            g_restartAtMs = now + 800UL;
        }
    }

    // --- Canli olcum: saniyede bir ---
    static unsigned long lastLive = 0;
    if (now - lastLive >= 1000UL) {
        lastLive = now;
        bleUpdateLive();
    }

    // --- Gecmis ---
    if (g_histReq) {
        g_histReq = false;
        bleStartHistory();
    }
    if (s_histSending && (now - s_histLastMs) >= 20UL) {
        s_histLastMs = now;
        if (!g_bleConnected) {
            s_histSending = false;
        } else if (g_chHist->notify(s_histPkt[s_histNext], 12)) {
            s_histFail = 0;
            if (++s_histNext >= s_histTotal) s_histSending = false;
        } else if (++s_histFail >= 25) {          // ~0,5 sn gonderilemedi: vazgec (uygulama yeniden ister)
            s_histSending = false;
            logMessage("BLE: gecmis gonderimi yarida kaldi.");
        }
    }
}

void serviceRestart(unsigned long now) {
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
    int16_t tzMin               = g_prefs.getShort("tzMin",     180);   // telefondan gelen saat dilimi (dk)
    if (g_screenEnabledMask == 0) g_screenEnabledMask = SCREEN_MASK_ALL;  // guvenlik: hicbiri secili degilse hepsini ac
    g_prefs.end();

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
    g_tzOffsetS                 = (int32_t)clampL(tzMin, -720, 840) * 60;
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
    g_intervals.setDefaults();
    g_calibration.setDefaults();
    g_params.setDefaults();
    g_screenEnabledMask = SCREEN_MASK_ALL;
    g_brightness = 100;
    applyBrightness();
    g_tzOffsetS = 10800;   // Bluetooth eslesmeleri serviceBLE() icinde ayrica silinir
    g_historyIndex = 0;
    g_historyCount = 0;
    g_historySeq++;
    logMessage("Fabrika ayarlari tamamlandi.");
}

// ============================================================================
// ============================================================================
// BOLUM 15: ZAMAN DAMGASI DUZELTME
// ============================================================================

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

// ============================================================================
// BOLUM 16: ZAMAN ve YARDIMCI FONKSIYONLARI
// ============================================================================

bool isTimeSynced() { return g_timeSynced; }

// UTC epoch; saat senkronu yoksa 0 doner (web ve kalibrasyon bunu "zaman yok" olarak yorumlar)
uint32_t getEpochTime() {
    return g_timeSynced ? (uint32_t)time(nullptr) : 0;
}

// Yerel saat (telefondan gelen dilim, varsayilan UTC+3) "SS:DD". Senkron yoksa gecici saat: acilistan itibaren 00:00'dan sayar. String kullanmaz.
void getTimeHM(char* out, size_t n) {
    uint32_t t = g_timeSynced ? (uint32_t)((int64_t)time(nullptr) + g_tzOffsetS) : (uint32_t)(millis() / 1000UL);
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
        case ESP_RST_SW:       r = "Yazilim (yeniden baslatma)"; break;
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