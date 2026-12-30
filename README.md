# Lema: kamus Inggris–Indonesia untuk PSP

**Dibuat oleh Dea Avega Editya. Dikembangkan dengan model Claude Opus 5.6.**

![Sampul Lema](docs/sampul.png)

Kamus luring yang ringan untuk PSP Go dan semua PSP lain (1000/2000/3000/Street) dengan custom firmware.

- 19.000+ lema Inggris, plus pencarian balik Indonesia → Inggris (13.400+ kata).
- **Arti** per jenis kata, definisi bahasa Inggris, contoh kalimat, bentuk tak beraturan (go – went – gone).
- **Tesaurus**: sinonim, lawan kata, kata terkait.
- **Kolokasi**: 70.000+ pasangan kata yang lazim (heavy rain, make a decision, rely on).
- **Pelafalan**: IPA UK dan US, cara baca ala Indonesia, petunjuk posisi mulut untuk bunyi sulit, dan suara kata.
- Riwayat, kata tersimpan, kata hari ini, saran saat salah ketik, lima tema pastel cerah (mint, langit, lavender, persik, lemon) dan satu tema gelap.

![Tampilan Lema](docs/tampilan.png)

## Pasang

1. Unduh `Lema-PSP.zip` dari [Releases](https://github.com/deavega/lema/releases/latest), lalu ekstrak.
2. Sambungkan PSP lewat USB. Di PSP Go, buka penyimpanan sistem (`ef0:`) atau M2 (`ms0:`).
3. Salin folder `Lema` ke `PSP/GAME/`:

```text
PSP/
└── GAME/
    └── Lema/
        ├── EBOOT.PBP
        ├── kamus.dat      (wajib)
        ├── suara_us.dat   (suara aksen Amerika, boleh tidak dipasang)
        └── suara_uk.dat   (suara aksen Inggris, boleh tidak dipasang)
```

4. Buka dari Game → Penyimpanan.

Kalau PSP macet di logo, matikan plugin CWCheat di `seplugins/game.txt` (ubah `1` menjadi `0`), lalu mulai ulang.

## Tombol

| Layar | Tombol |
|---|---|
| Cari | D-pad pilih huruf, X ketik, □ hapus, O kosongkan, analog pilih hasil, R buka, △ pindah ke daftar, SELECT tukar EN/ID, START menu |
| Halaman kata | L/R ganti tab, □ dengar, SELECT UK/US, △ simpan, O kembali, START cari lagi |
| Tesaurus, Kolokasi | D-pad pilih kata (artinya muncul di bawah), X buka kata itu |
| Pelafalan | D-pad pilih lafal, X dengar |

Huruf yang redup di papan tik berarti tidak ada kata dengan lanjutan itu.

## Cara baca

HURUF BESAR = suku kata yang ditekan. `ê` seperti "emas", `é` seperti "sate", `è` seperti "bebek". Huruf ganda dibaca panjang. Penjelasan lengkap ada di Menu → Panduan pelafalan.

## Mutu data

- Sekitar 6.200 lema inti (kata yang paling sering dipakai) ditulis khusus untuk aplikasi ini.
- Sisanya berasal dari sumber terbuka yang disaring otomatis dan **ditandai ≈**. Sebagian bisa kurang tepat; definisi bahasa Inggrisnya bisa dipakai untuk memeriksa.
- Kolokasi dihitung dari buku berbahasa Inggris, bukan disusun ahli bahasa.
- Suara dibuat komputer, bukan rekaman penutur. Semua lema inti punya suara UK dan US; dari seluruh lema, sekitar 10.200 punya suara US dan 7.200 punya suara UK. Kata lain tetap punya IPA dan cara baca.

## Sumber dan lisensi

| Bagian | Sumber | Lisensi |
|---|---|---|
| Definisi, tesaurus | WordNet 3.0, Princeton University | WordNet License |
| Terjemahan tambahan | Wordnet Bahasa (Open Multilingual Wordnet) | MIT |
| Terjemahan tambahan | FreeDict/WikDict eng-ind dan data Wiktionary | CC BY-SA 3.0 |
| Kolokasi | Google Books Ngram, lewat marmooo/google-ngram-small-en | CC BY |
| Pelafalan | CMUdict; open-dict-data/ipa-dict; eSpeak NG | BSD; MIT; GPL-3.0 (alat) |
| Suara US | Piper, model LibriTTS-R | CC BY 4.0 |
| Suara UK | Piper, model Cori (LibriVox) | domain publik |
| Huruf | Inter; DejaVu Sans | OFL; bebas |
| Dekoder MP3 | minimp3 | CC0 |

Teks lisensi yang wajib disertakan ada di folder `lisensi/`. `kamus.dat` memuat data CC BY-SA, jadi pembagian ulangnya mengikuti CC BY-SA.

## Membangun

`make` dengan [pspdev](https://github.com/pspdev/pspdev). Berkas suara tidak disimpan di repo ini; ambil dari Releases. Skrip data membaca sumber mentah dari folder `../data` dan menulis ke `../build`. Urutannya: `colo_count.py`, `build.py`, `susun.py`, `paket.py`, `rekam.py us|uk`, `kemas_suara.py` di folder `tools/`. Arti dan sinonim inti bisa disunting langsung di `data/inti*.txt` dan `data/tesaurus.txt`.
