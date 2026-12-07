# قطمة — موقع المواد الستة (الكود فقط)

كود موقع المواد الستة على GitHub. الريبو فيه الكود بس: مفيش فيديوهات، ولا صور، ولا ملفات PDF.

## الصفحات

| الملف | المادة |
| --- | --- |
| `courses/index.html` | فهرس المواد الستة |
| `courses/web.html` | تطوير الويب |
| `courses/data-structures.html` | هياكل البيانات |
| `courses/database.html` | قواعد البيانات |
| `courses/networks.html` | الشبكات |
| `courses/oop.html` | البرمجة الكائنية |
| `courses/software-engineering.html` | هندسة البرمجيات |

## ملفات الكود اللي جانب الصفحات

- `courses/ds/main.cpp` و `courses/ds/registration.h` و `courses/ds/data_structures.h` — مشروع هياكل البيانات
- `courses/oop/rectangle.cpp` — تاسك OOP
- `courses/networks/pt-commands.txt` — أوامر Packet Tracer
- `courses/db/qatma_db.sql` — سكربت قاعدة البيانات
- `js/video-duration.js` — بيقرا مدة كل فيديو من الملف نفسه ويكتبها في مكانها على الصفحة، عشان مفيش رقم مكتوب بإيد

## الفيديوهات والصور والـ PDF

مش موجودة في الريبو عن قصد. كل صفحة بتشاور على الفيديو والـ ERD وملفات الـ PDF على الموقع الشغّال:

https://hffcccbugv-arch.github.io/qatma/

## تشغيل الموقع على جهازك

من فولدر الريبو:

```
python3 -m http.server 8000
```

وبعدين افتح `http://localhost:8000/courses/`.
