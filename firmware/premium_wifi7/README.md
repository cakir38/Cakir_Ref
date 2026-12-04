# premium_wifi7 – Wi-Fi AP sürümü (ESP32-C3 Super Mini + SHT45 + ST7789)

Bu klasör **Wi-Fi sistemi**dir. Bluetooth sistemi (**premium ble8**) ayrı bir üründür:
uygulaması deponun kökünde, cihaz yazılımı `firmware/premium_ble8/` klasöründe.

| | premium_wifi7 | premium ble8 |
|---|---|---|
| Bağlantı | Cihazın kendi Wi-Fi ağı (SoftAP, kalıcı) | Bluetooth LE |
| Arayüz | Cihazdaki web sayfası (192.168.4.1), tamamen çevrimdışı | Telefon uygulaması (PWA, Android Chrome) |
| Dosya | `firmware/premium_wifi7/premium_wifi7.ino` | `firmware/premium_ble8/premium_ble8.ino` + depo kökü |
| Sürüm | 7.0.1 (eski numara: V20.0.2) | 8.0.0 |
| OTA | Var (`/update`) | Yok (USB ile) |

## Yükleme (Arduino IDE)
- Çekirdek: **Arduino-ESP32 3.x** (3.3.0 ile derlendi). Kart: ESP32C3 Dev Module, **USB CDC On Boot: Enabled**.
- Bölüm şeması OTA destekli: **Minimal SPIFFS (1.9MB APP with OTA)**.
- **Tools → Erase All Flash Before Sketch Upload = Disabled** (aksi halde web'den değiştirilen şifreler her yüklemede silinir).
- Kütüphaneler: Adafruit GFX, Adafruit ST7735 and ST7789, Adafruit SHT4x, **ArduinoJson 6.21.x** (7.x değil).
  QRCode kütüphanesi **gerekmez** (7.0.1'den itibaren QR üretici koda gömülü).
- Klasör adı ile `.ino` adı aynı olmalı: `premium_wifi7/premium_wifi7.ino`.

Derleme sonucu (3.3.0, Minimal SPIFFS): program ~1,26 MB (%63), RAM ~40 KB (%12).

## Varsayılanlar (kodda `namespace WiFiConfig`)
- Wi-Fi adı: `CAKIR_REF`, Wi-Fi şifresi: `CakirRef2026`
- Yönetici (web) şifresi ve OTA şifresi: `cakir2026`
- Şifreler web arayüzünden değiştirilebilir ve kalıcıdır; koddaki değeri değiştirip yeniden yüklerseniz kod değeri kazanır.

## Kullanım
Ekran dizisi: ölçüm ekranları → durum → **Wi-Fi QR** → **Web QR**. Telefonla Wi-Fi QR'ını okutun,
ardından Web QR'ı (veya captive portal bildirimini) açın.

## Değişiklik notları
- **7.0.1**: Arduino-ESP32 3.3 çekirdeğinde ESP-IDF'in kendi `qrcode.h` dosyası QRCode kütüphanesinin önüne geçip
  derleme hatası veriyordu (`'QRCode' was not declared`). QR üretici (ricmoo/QRCode, MIT) koda gömüldü.
- **7.0.0**: V20.0.2'den yalnızca ürün adı/sürüm yazıları değişti. Ölçüm, kalibrasyon, geçmiş, ekranlar,
  parlaklık, watchdog, OTA ve şifre mantığı aynen korundu.
