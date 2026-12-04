# premium ble8 – Kurulum (cihaz + Android uygulaması)

premium ble8 iki parçadan oluşur:

1. **Cihaz yazılımı**: `firmware/premium_ble8/premium_ble8.ino` (ESP32-C3 + SHT45 + ST7789, Bluetooth LE).
2. **Telefon uygulaması (PWA)**: bu deponun kökü. Adres: **https://cakir38.github.io/Cakir_Ref/**

İnternet yalnızca uygulamayı telefona ilk kez yüklerken gerekir; sonrasında her şey internetsiz çalışır.

## 1) Cihaza yazılımı yükleme (Arduino IDE)
Ayrıntılar: `firmware/premium_ble8/README.md`. Kısaca:
- Arduino-ESP32 **3.x** çekirdeği, kart **ESP32C3 Dev Module**, **USB CDC On Boot: Enabled**.
- Kütüphane Yöneticisi'nden: **NimBLE-Arduino** (h2zero, 2.x), **Adafruit GFX**, **Adafruit ST7735 and ST7789**,
  **Adafruit SHT4x** (BusIO ve Unified Sensor kendiliğinden gelir). QRCode kütüphanesi gerekmez.
- **Tools → Erase All Flash Before Sketch Upload = Disabled** (yoksa ayarlar ve eşleşmeler her yüklemede silinir).
- Yükleyin. Açılışta ekranda **TELEFON UYGULAMASI** QR kodu ve cihazın Bluetooth adı (`CAKIR_REF-XXXX`) görünür.

## 2) Uygulamayı telefona kurma (Android)
1. Cihaz ekranındaki QR'ı telefonla okutun (veya Chrome'da yukarıdaki adresi açın).
2. Chrome menüsü ⋮ → **Uygulamayı yükle** (veya *Ana ekrana ekle*).
3. Ana ekranda **ÇAKIR ble8** simgesi çıkar. Bundan sonra internetsiz açılır.

## 3) Kullanım
- Telefonda **Bluetooth açık** olmalı. Android 11 ve altında **Konum** da açık olmalı (Android şartı);
  Android 12 ve üstünde "Yakındaki cihazlar" izni istenir, izin verin.
- **Cihazı ara ve bağlan** → listeden `CAKIR_REF-XXXX` seçin.
- Bağlanınca uygulama telefonun saatini ve saat dilimini cihaza otomatik gönderir.
- İlk **ayar kaydında** (veya yeniden başlat / geçmişi temizle / fabrika komutlarında) Android eşleşme penceresi açar:
  **cihaz ekranında beliren 6 haneli kodu** girin. Bu bir kez yapılır; kod her eşleşmede farklıdır.
- **Grafik** sekmesindeki **PDF indir** düğmesi özet, grafik ve tüm kayıtları A4 PDF raporu olarak indirir.
- **Cihaz olmadan dene (demo)** ile uygulamayı cihaz bağlamadan gezebilirsiniz.

## Bilinen sınırlar
- Web Bluetooth yalnızca **Android Chrome** (ve Chromium tabanlıları) içindir. iPhone'da çalışmaz.
- Bağlantı uygulama **açıkken** sürer; arka planda izleme yoktur. Uzun izleme için Bilgi sekmesinden
  **"Ekran kapanmasın"** seçeneğini açın.
- Cihaz aynı anda **tek telefona** bağlanır.
- **Fabrika ayarından sonra** telefonun Bluetooth ayarlarında eski `CAKIR_REF-XXXX` eşleşmesini **unutun**
  (cihaz eşleşmeleri sildiği için eski eşleşme çalışmaz).
- Wi-Fi kullanan cihaz **premium_wifi7**'dir ve bu uygulamayla çalışmaz; kendi web arayüzünü kullanır
  (bkz. `firmware/premium_wifi7/README.md`).

## Güncelleme
Uygulama dosyalarını değiştirdiğinizde `sw.js` içindeki `VERSION` değerini (örn. `premium-ble8-v8.0.1`) artırın;
telefon yeni sürümü bir sonraki internetli açılışta alır. GitHub'a yüklenen değişiklik 1–2 dakikada yayına çıkar.
