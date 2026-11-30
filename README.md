# hexdump

simple hexdump

# Build
gcc -Wall -o hexdump hexdump.c

## Pemakaian
    ./hexdump file
    ./hexdump -n 16 file       # batasi jumlah byte
    ./hexdump -s 0x10 file     # mulai dari offset
