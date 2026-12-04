# Çakır Referans Cihazı – iki sistem

ESP32-C3 Super Mini + SHT45 + ST7789 referans sıcaklık/nem cihazı için iki ayrı ürün:

| Ürün | Bağlantı | Cihaz yazılımı | Arayüz |
|---|---|---|---|
| **premium ble8** | Bluetooth LE | `firmware/premium_ble8/premium_ble8.ino` (8.0.0) | Telefon uygulaması (bu deponun kökü): **https://cakir38.github.io/Cakir_Ref/** |
| **premium_wifi7** | Cihazın kendi Wi-Fi ağı | `firmware/premium_wifi7/premium_wifi7.ino` (7.0.1) | Cihazdaki çevrimdışı web sayfası (192.168.4.1) |

Pinler, ölçüm, kalibrasyon, 30 kayıtlık geçmiş ve ekranlar iki üründe aynıdır; fark yalnızca bağlantı ve arayüzdür.

## Belgeler
- **premium ble8** kurulum ve kullanım: [`KURULUM.md`](KURULUM.md)
- Cihaz ↔ uygulama BLE sözleşmesi: [`PROTOKOL.md`](PROTOKOL.md)
- premium ble8 cihaz yazılımı: [`firmware/premium_ble8/README.md`](firmware/premium_ble8/README.md)
- premium_wifi7 cihaz yazılımı: [`firmware/premium_wifi7/README.md`](firmware/premium_wifi7/README.md)

## Depo düzeni
```
index.html, sw.js, manifest.webmanifest, icon-*.png   premium ble8 telefon uygulaması (GitHub Pages kökten yayınlar)
KURULUM.md, PROTOKOL.md                               premium ble8 belgeleri
firmware/premium_ble8/                                premium ble8 cihaz yazılımı (Arduino)
firmware/premium_wifi7/                               premium_wifi7 cihaz yazılımı (Arduino)
```
