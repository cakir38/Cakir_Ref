# premium ble8 – Bluetooth LE sürümü (ESP32-C3 Super Mini + SHT45 + ST7789)

Bu klasör **premium ble8**'in cihaz yazılımıdır. Telefon uygulaması deponun kökündedir
(**https://cakir38.github.io/Cakir_Ref/**). İkisi `PROTOKOL.md` (p1) sözleşmesiyle konuşur.

| | |
|---|---|
| Sürüm | 8.0.0 |
| Bağlantı | Bluetooth LE (NimBLE). Wi-Fi tamamen kapalı |
| Bluetooth adı | `CAKIR_REF-XXXX` (XXXX = MAC'in son 2 baytı) |
| Pinler | premium_wifi7 ile aynı (dosyanın başındaki tablo) |
| Ölçüm / kalibrasyon / geçmiş / ekranlar | premium_wifi7 ile aynı ortak kod |

## Yükleme (Arduino IDE)
- Çekirdek: **Arduino-ESP32 3.x** (3.3.0 ile derlendi). Kart: **ESP32C3 Dev Module**, **USB CDC On Boot: Enabled**.
- Partition Scheme: **Default 4MB with spiffs** yeterli (BLE sürümünde OTA yok; güncelleme USB ile).
- Kütüphaneler (Kütüphane Yöneticisi):
  - **NimBLE-Arduino** (h2zero) **2.x** – 2.6.0 ile derlendi
  - **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**, **Adafruit SHT4x Library**
    (Adafruit BusIO ve Adafruit Unified Sensor bağımlılık olarak gelir)
  - QRCode kütüphanesi **gerekmez** (QR üretici koda gömülü)
- **Tools → Erase All Flash Before Sketch Upload = Disabled** (aksi halde ayarlar ve Bluetooth eşleşmeleri silinir).
- Klasör adı ile `.ino` adı aynı olmalı: `premium_ble8/premium_ble8.ino`.

Derleme sonucu (3.3.0, Default 4MB): program ~760 KB (%57), RAM ~26 KB (%7).

## Ayarlar (kodda `namespace BleConfig`)
| Ayar | Varsayılan | Açıklama |
|---|---|---|
| `DEVICE_NAME` | `CAKIR_REF` | Bluetooth adı (uygulama `CAKIR_REF` ile başlayanları listeler) |
| `NAME_ADD_MAC` | `true` | Ada `-XXXX` eki (yan yana birden fazla cihaz) |
| `APP_URL` | `https://cakir38.github.io/Cakir_Ref/` | Ekrandaki uygulama QR'ı |
| `FIXED_PASSKEY` | `0` | 0 = her eşleşmede rastgele 6 hane (önerilen) |
| `TX_POWER_DBM` | `9` | Yayın gücü |
| `TIME_SYNC_TOLERANCE_S` | `600` | Saat ayarlıyken eşleşmesiz telefondan kabul edilen en büyük düzeltme |

## Ekranlar
Ana (büyük rakam) → Göstergeler → Grafik → Durum → **Telefon uygulaması QR** (yalnızca telefon bağlı değilken).
Kısa basış: sonraki ekran. Uzun basış: otomatik döngüyü durdur/devam.
Eşleşme sırasında **6 haneli kod** ekranı kendiliğinden açılır; eşleşme bitince önceki ekrana dönülür.
Durum çubuğundaki Bluetooth simgesi: gri = yayında, mavi = telefon bağlı, yeşil = eşleşmiş bağlantı, kırmızı = BT hatası.

## Güvenlik
- Ölçüm okuma (LIVE/HIST/INFO) ve saat gönderme (TIME) açık; **ayar yazma ve komutlar eşleşme ister**
  (bonding + MITM + Secure Connections, passkey cihaz ekranında).
- Saat ayarlıyken eşleşmesiz bir telefon saati en fazla 10 dk düzeltebilir; büyük değişiklik eşleşme ister.
- Fabrika ayarı Bluetooth eşleşmelerini de siler; sonrasında telefonda eski eşleşmeyi unutun.

## Test durumu
- Arduino-ESP32 3.3.0 + NimBLE-Arduino 2.6.0 ile `-Wall -Wextra` uyarısız derlendi.
- Cihazın ürettiği LIVE/HIST/SETT baytları ve uygulamanın yazdığı SETT/TIME baytları, uygulamanın kendi
  çözücüsüyle otomatik karşılaştırıldı (13/13).
- **Gerçek donanımda henüz denenmedi**: ilk yüklemede seri monitörü (115200) açık tutun; `BLE yayinda: CAKIR_REF-XXXX`
  satırını görmelisiniz.
