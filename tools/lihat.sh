# lihat.sh "skrip" gambar... : bangun simulator, jalankan, gabung tangkapan
cd "$(dirname "$0")/.." && mkdir -p ../build /tmp/o; gcc -g -O1 -fsanitize=address,undefined -Wall -Wno-misleading-indentation -Wno-format-truncation -Isrc -o ../build/host src/host.c src/app.c 2>&1 | grep -E "error|warning"
rm -f /tmp/o/*; [ -z "$SIMPAN" ] && rm -f /tmp/sv; echo "$1" | ../build/host kamus.dat /tmp/sv /tmp/o 2>&1 | head -40; cd /tmp/o; montage $(ls *.ppm) -tile 2x -geometry +4+4 -background '#555' /tmp/m.png
