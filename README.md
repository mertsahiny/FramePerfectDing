# FramePerfect Ding

Geometry Dash 2.2091 ve Geode için geliştirilen bir mod projesi. Projenin iki ayrı geliştirme hattı bulunur.

## Kararlı sürüm

`main` dalı, oyuncuların kullanacağı tamamlanmış mod için ayrılmıştır: otomatik frame-perfect algılama, kısa bir ding sesi ve sol üstte minimum FPS eşiğini gösteren bir bildirim. Amaç, hata ayıklama/test katmanı gibi değil, bağımsız ve normal bir Geode modu gibi çalışmasıdır.

**Mevcut durum:** SDK metadata/CI uyumluluk sorunu düzeltildi. Frame-perfect algılama algoritması ve oyun içi kancalar henüz tamamlanmadı. Bu depoda doğrulanmış, tamamlanmış bir sürüm bulunmuyor. experimental derlemesini kararlı sürüm olarak değerlendirmeyin.

## Experimental

`experimental` dalı kendi GitHub Actions iş akışına sahiptir ve Debug derlemesi kullanır. Algılama denemeleri ve yeni özellikler bu dalda geliştirilir. Buradaki değişiklikler otomatik olarak kararlı sürüme aktarılmaz.

## Derleme hedefleri

- Geometry Dash 2.2091, Windows x64
- GitHub Actions tarafından kurulan Geode SDK
- Kararlı iş akışı: `main`
- Experimental iş akışı: `experimental`

İş akışları ayrı derleme çıktıları üretir. Derlemenin başarılı olması yalnızca paketin oluşturulabildiğini doğrular; oyun içi algılamanın doğruluğunu kanıtlamaz.
