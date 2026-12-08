Gemini, Claude ашигласан.
main.c алдаануудаа асууж тодруулж, terminal дээр шалгахад ашиглах код буюу 
chcp 65001
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
gcc -Wall -Wextra -std=c99 main.c -o main
.\main
туслуулсан.
