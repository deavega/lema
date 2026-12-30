/* Panduan bunyi bahasa Inggris untuk penutur Indonesia: lambang IPA, cara baca, contoh, petunjuk */
typedef struct { const char *s, *b, *c, *t; u8 g; } Bunyi;
static const Bunyi BN[] = {
 {"iː", "ii", "sheep", "I panjang. Bibir melebar seperti tersenyum, tahan sedikit lebih lama.", 0},
 {"ɪ", "i", "ship", "I pendek dan santai, antara “i” dan “e”. Jangan dipanjangkan: ship beda dengan sheep.", 0},
 {"e", "è", "bed", "Seperti “e” pada “bebek” atau “nenek”.", 0},
 {"æ", "ae", "cat", "Buka mulut lebar seperti “a”, tetapi ucapkan “è”. Tidak ada di bahasa Indonesia.", 0},
 {"ʌ", "a", "cup", "A pendek dan ringan, mulut hanya setengah terbuka.", 0},
 {"ɑː", "aa", "father", "A panjang dari belakang mulut, seperti saat dokter meminta bilang “aaa”.", 0},
 {"ɒ", "o", "hot", "O pendek dengan bibir sedikit bulat (Inggris UK). Di US menjadi “aa”.", 0},
 {"ɔː", "oo", "law", "O panjang, bibir membulat.", 0},
 {"ʊ", "u", "book", "U pendek dan santai, bibir tidak perlu maju.", 0},
 {"uː", "uu", "food", "U panjang, bibir maju dan bulat.", 0},
 {"ə", "ê", "about", "E pepet seperti pada “emas”. Bunyi tersering dalam bahasa Inggris, selalu tanpa tekanan.", 0},
 {"ɜː", "êê", "bird", "E pepet yang dipanjangkan. Di US ditambah r: “êêr”.", 0},
 {"eɪ", "éi", "day", "Mulai dari “é” lalu meluncur ke “i”. Jangan berhenti di “é”.", 1},
 {"aɪ", "ai", "time", "Seperti “ai” pada “pantai”, diucapkan penuh.", 1},
 {"ɔɪ", "oi", "boy", "Seperti “oi” pada “amboi”.", 1},
 {"aʊ", "au", "now", "Seperti “au” pada “kerbau”, diucapkan penuh.", 1},
 {"əʊ", "ou", "go", "UK: mulai dari “ê” lalu ke “u”. Jangan dibaca “o” saja.", 1},
 {"oʊ", "ou", "go", "US: mulai dari “o” lalu ke “u”. Jangan dibaca “o” saja.", 1},
 {"ɪə", "iê", "near", "Mulai dari “i” lalu turun ke “ê” (UK).", 1},
 {"eə", "èê", "hair", "Mulai dari “è” lalu turun ke “ê” (UK).", 1},
 {"ʊə", "uê", "tour", "Mulai dari “u” lalu turun ke “ê” (UK).", 1},
 {"θ", "th", "think", "Ujung lidah di antara gigi atas dan bawah, lalu tiup. Tanpa getar suara. Bukan “t” atau “s”.", 2},
 {"ð", "dh", "this", "Posisi lidah sama dengan th pada think, tetapi pita suara bergetar. Bukan “d”.", 2},
 {"ʃ", "sy", "shoe", "Seperti “sy” pada “syarat”, bibir agak maju.", 2},
 {"ʒ", "zy", "vision", "Seperti “sy” tetapi pita suara bergetar.", 2},
 {"tʃ", "c", "chair", "Seperti “c” pada “cari”, dengan embusan lebih kuat.", 2},
 {"dʒ", "j", "job", "Seperti “j” pada “jalan”, lebih tebal.", 2},
 {"v", "v", "very", "Gigi atas menyentuh bibir bawah dan pita suara bergetar. Jangan dibaca “f”.", 2},
 {"z", "z", "zoo", "Seperti “z” pada “zaman”, harus bergetar. Jangan dibaca “s”.", 2},
 {"r", "r", "red", "Lidah melengkung ke belakang tanpa bergetar. Bukan r Indonesia.", 2},
 {"ŋ", "ng", "sing", "Seperti “ng” pada “senang”. Di akhir kata, g tidak dibunyikan.", 2},
 {"j", "y", "yes", "Seperti “y” pada “yakin”.", 2},
 {"w", "w", "wine", "Bibir membulat maju, tidak menyentuh gigi. Beda dengan v.", 2},
 {"h", "h", "house", "Embusan ringan dari tenggorokan, tetap terdengar di awal kata.", 2},
};
#define NBN ((int)(sizeof BN / sizeof *BN))
static const char *const BG[] = {"VOKAL TUNGGAL", "VOKAL RANGKAP", "KONSONAN"};
static const char *const BTIP[] = {
 "HURUF BESAR = suku kata yang ditekan. Ucapkan lebih keras, tinggi, dan panjang. Salah tekanan sering membuat kata tidak dikenali.",
 "ê dibaca seperti “emas”, é seperti “sate”, è seperti “bebek”. Huruf ganda (ii, aa, oo) dibaca panjang.",
 "Pada aksen US, t di antara dua vokal melunak menjadi d ringan: water dibaca WOO-dêr.",
 "Pada aksen UK, r setelah vokal tidak dibunyikan: car dibaca kaa. Pada US tetap dibunyikan: kaar.",
 "Bunyikan konsonan akhir dengan jelas. Bed, bet, dan bad adalah tiga kata yang berbeda.",
};
#define NBTIP ((int)(sizeof BTIP / sizeof *BTIP))
