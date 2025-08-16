#!/bin/bash
echo "Đang biên dịch chương trình..."
gcc main.c -o main
if [ $? -ne 0 ]; then
    echo "Lỗi biên dịch!"
    exit 1
fi
echo "Hoàn tất! File chạy: ./main"
./main
