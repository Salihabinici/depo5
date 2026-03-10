Linux Syslog Yönetimi ve Bağlı Liste Uygulaması
Bu çalışma, Linux işletim sistemindeki sistem günlükleri (Syslog) mekanizmasının işleyişini anlamak ve bu verileri dinamik bir veri yapısı olan Bağlı Liste (Linked List) ile modellemek amacıyla geliştirilmiştir.

1. Syslog Mekanizması Nedir?
Syslog, Unix ve Linux tabanlı sistemlerde çekirdek (kernel), sistem servisleri ve uygulamalar tarafından oluşturulan olay kayıtlarını (log) standart bir formatta toplayan, ileten ve saklayan bir protokoldür.

Kullanım Amaçları:
Hata Ayıklama (Debugging): Sistemde meydana gelen çökmelerin veya uygulama hatalarının kaynağını tespit etmek.
Güvenlik Denetimi: Yetkisiz erişim denemelerini veya sistemdeki şüpheli hareketleri izlemek.
Sistem İzleme: Kaynak kullanımı, disk doluluğu ve servis durumlarını takip ederek sistem sağlığını korumak.

2. Bağlı Liste Yapısı ile Log Yönetimi
Sistem günlükleri doğası gereği süreklidir ve sayısı önceden kestirilemez. Bu nedenle, sabit boyutlu diziler yerine dinamik bir yapı olan Çift Yönlü Bağlı Liste (Doubly Linked List) kullanımı tercih edilmiştir.

Tercih Edilen Bağlı Liste Türü: Çift Yönlü Bağlı Liste
Bu projede veriler, her bir düğümün kendisinden önceki ve sonraki düğümü işaret ettiği "Çift Yönlü Bağlı Liste" yapısında tutulmaktadır.

Tercih Etme Sebepleri ve Syslog İlişkisi:
Dinamik Boyutlandırma: Linux sistemlerde saniyeler içinde binlerce log oluşabilir. Bağlı listeler, bellekte çalışma anında (runtime) yer ayırarak sistemin kilitlenmesini önler ve esneklik sağlar.
Kronolojik Analiz: Loglar zaman damgalı verilerdir. Çift yönlü yapı sayesinde, hem en eski kayıtlardan (Head) güncele doğru, hem de en son oluşan hatalardan (Tail) geriye doğru hızlıca tarama yapılabilir.
Hızlı Ekleme: Yeni bir log oluştuğunda, listenin sonuna (Tail) ekleme yapmak sabit zaman karmaşıklığı ($O(1)$) ile gerçekleşir. Bu, sistem performansını etkilemeden log tutmayı sağlar.

3. Uygulama Bileşenleri ve Teknik Detaylar
Uygulama, temel olarak bir Syslog kaydının sahip olması gereken tüm standart bileşenleri simüle eder:
Log Düğüm Yapısı: Her bir düğüm benzersiz bir ID, zaman damgası, öncelik seviyesi (INFO, WARN, ERROR) ve mesaj içeriği barındırır.
Bellek Yönetimi: Programın sağlıklı çalışması için malloc ile dinamik bellek tahsisi yapılmış ve program sonunda free komutu ile bellek sızıntıları (memory leak) önlenmiştir.
İsimlendirme Standartları: Değişken ve fonksiyon isimleri, "Clean Code" prensiplerine uygun olarak işlevlerini doğrudan yansıtacak şekilde belirlenmiştir.

4. Kullanım ve Çalıştırma
Uygulamanın kaynak kodu C dilinde yazılmıştır. Terminal üzerinden standart C derleyicileri kullanılarak derlenebilir. Çalıştırıldığında, sistemde oluşan örnek log kayıtlarını bağlı listeye ekler ve bunları kronolojik sıra ile ekrana dökerek bellek temizliği yapar.
