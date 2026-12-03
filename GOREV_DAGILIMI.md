# GOREV_DAGILIMI -- BLP 205 Final Projesi

## Modül 2 -- Yığın (Stack) ve Kuyruk (Queue)

- **Ad-soyad:** Baran Ceviz
- **Öğrenci numarası:** 202507012081
- **Ana sorumluluk:** Modül 2 -- bağlı liste tabanlı Stack ve Queue

### Sorumluluk kapsamı ve dosyalar

Bu bağımsız Modül 2 paketinde aşağıdaki dosyalar ve işlevler yer alır:

- `Models.h`: `Student`, `Action` ve `ActionType` tanımları.
- `Queue.h`: `StudentQueue` sınıfı; `enqueue`, `dequeue`, `display`, `addFront`, `removeRear`, `clear`, `isEmpty` ve `size`.
- `Stack.h`: `ActionStack` sınıfı; `push`, `pop`, `peek`, `display`, `clear`, `isEmpty` ve `size`.
- `Modul2.h` / `Modul2.cpp`: `runModul2`, öğrenci ekleme, sıradaki öğrenciye hizmet verme, işlem geçmişini görüntüleme, Undo ve giriş kontrolü.
- `main.cpp`: Modül 2'yi bağımsız çalıştıran test giriş noktası.

### Uygulanan veri yapıları

- Öğrenci bekleme sırası tek yönlü bağlı liste tabanlı kuyrukta tutulur. `enqueue` sona ekler, `dequeue` baştan çıkarır ve listeleme FIFO sırasını gösterir.
- İşlem açıklamaları tek yönlü bağlı liste tabanlı yığında tutulur. `push` en üste ekler, `pop` en üstten çıkarır, `peek` en üsttekini çıkarmadan gösterir ve listeleme LIFO sırasını gösterir.
- Undo, son `ENQUEUE` işlemini kuyruk sonundan kaldırır veya son `DEQUEUE` işlemiyle hizmet alan öğrenciyi kuyruğun başına geri ekler.

### Test ve doğrulama

Önceki çalışma sürümünde üç öğrenci ekleme, FIFO listeleme, Dequeue, işlem geçmişi, Peek ve Dequeue işlemini Undo ile geri alma adımları kullanıcı ekranında gözlenmiştir.

Bu temiz paket ayrıca GCC ile derlenmiş ve otomatik girdi kontrollerinden geçirilmiştir. Modül 2 paketi GCC kullanılarak C++11 standardında başarıyla derlenmiştir.

Aşağıdaki işlemler Windows ortamında etkileşimli olarak test edilmiştir:

Öğrenci ekleme (Enqueue)

Bekleme kuyruğunu FIFO sırasıyla listeleme

Sıradaki öğrenciye hizmet verme (Dequeue)

İşlem geçmişini LIFO sırasıyla görüntüleme

Son işlemi görüntüleme (Peek)

Son işlemi geri alma (Undo / Pop)

Boş kuyruk kontrolü

Boş Stack kontrolü

Boş kuyrukta Dequeue denemesi

Test sonuçları başarılıdır. Ayrıntılar `TEST_SENARYOLARI.md` dosyasındadır.

### Entegrasyon durumu

Bu klasör Modül 2'nin bağımsız test sürümüdür. Dört modülün ortak ana menüye entegrasyonu bu pakette tamamlanmış olarak beyan edilmemektedir. Grup entegrasyonu ve diğer üyelerin görevleri, gerçek katkılar doğrulandığında ortak depo belgelerine eklenmelidir.
