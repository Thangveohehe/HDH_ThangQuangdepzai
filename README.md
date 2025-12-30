🐚 Mini Shell – BTL Hệ Điều Hành

Đề tài 4: Xây dựng ứng dụng shell (tương tự bash)

📌 1. Giới thiệu

Đây là chương trình mini shell được xây dựng bằng ngôn ngữ C, mô phỏng các chức năng cơ bản của bash shell trong hệ điều hành Linux/Unix.

Chương trình cho phép người dùng nhập lệnh, xử lý và thực thi lệnh nội trú, ngoại trú, hỗ trợ pipe, redirection, chạy lệnh nền, các loại dấu ngoặc và wildcard.

📌 2. Môi trường phát triển

Ngôn ngữ: C

Hệ điều hành: Linux / macOS

Compiler: gcc

Chuẩn: POSIX

Build tool: make

📌 3. Các chức năng đã cài đặt
✅ 3.1. Thực thi lệnh

Thực thi lệnh ngoại trú (ls, cat, wc, sleep, …)

Thực thi lệnh nội trú (builtin)

Các lệnh nội trú đã cài đặt:

cd

pwd

echo

set

unset

export

jobs

✅ 3.2. Redirection (Chuyển hướng I/O)

> : ghi đè output

>> : ghi nối tiếp

< : đọc input từ file

Ví dụ:

echo hello > out.txt
cat < out.txt

✅ 3.3. Pipe |

Cho phép kết nối output của lệnh trước làm input cho lệnh sau.

Ví dụ:

ls | wc -l
ls *.c | wc -l

✅ 3.4. Chạy lệnh nền &

Cho phép thực thi lệnh nền mà không block shell.

Ví dụ:

sleep 5 &

✅ 3.5. Xử lý dấu ngoặc (quote)
🔹 Single quote '...'

Giữ nguyên chuỗi bên trong

Không expand biến, wildcard hay backtick

Ví dụ:

echo '$HOME'

🔹 Double quote "..."

Cho phép expand biến môi trường

Cho phép command substitution

Ví dụ:

echo "$HOME"
echo "Thu muc hien tai la `pwd`"

🔹 Backtick `...`

Thực thi lệnh con và thay thế bằng output của lệnh

Ví dụ:

echo `pwd`

✅ 3.6. Wildcard * và ?

* : match 0 hoặc nhiều ký tự

? : match đúng 1 ký tự

Wildcard không được expand khi nằm trong '...' hoặc "..."

Ví dụ:

ls *.txt
ls main?.txt

📌 4. Kiến trúc chương trình

Chương trình được chia thành các module chính:

Parser

Tách token

Xử lý '...', "...", `...`

Expansion

Xử lý wildcard *, ?

Builtin

Các lệnh nội trú

Execution

Thực thi lệnh ngoại trú

Hỗ trợ pipe, redirection

Job control

Quản lý lệnh nền

📌 5. Biên dịch và chạy chương trình
🔧 Biên dịch
make

▶️ Chạy shell
./test

📌 6. Một số lệnh test tiêu biểu
echo "Thu muc hien tai la `pwd`"
ls *.c | wc -l
echo hello > test.txt
cat test.txt
sleep 5 &

📌 7. Kết luận

Chương trình đã:

Hoàn thành đầy đủ yêu cầu đề tài

Hoạt động đúng chuẩn hành vi của bash

Kết hợp đúng các chức năng: pipe, redirection, wildcard, quote, background job

Đây là một mini shell hoàn chỉnh phục vụ cho việc học tập và tìm hiểu cơ chế hoạt động của shell trong hệ điều hành.

👤 Sinh viên thực hiện

Họ tên: Thắng Quang đẹp zai nhất hệ mặt trời

Môn học: Hệ Điều Hành

"------------------------------
=================================="
Dưới đây là BỘ LỆNH TEST ĐẦY ĐỦ + KẾT QUẢ MONG ĐỢI, bạn có thể copy chạy từng dòng trong shell của bạn và đối chiếu trực tiếp khi demo / chấm bài.

📌 Giả sử thư mục hiện tại ban đầu có (ví dụ):

main.c  a.c  b.c
1.txt  in.txt  out.txt

🧪 I. TEST LỆNH NGOẠI TRÚ
1️⃣ pwd
pwd


👉 Kết quả (ví dụ):

/Users/thangveo/Documents/test_BTL_HDH

2️⃣ ls
ls


👉 In ra danh sách file/thư mục hiện có.

🧪 II. TEST LỆNH NỘI TRÚ (BUILTIN)
3️⃣ cd
cd ..
pwd


👉 Thư mục thay đổi lên thư mục cha.

cd -
pwd


👉 Quay lại thư mục trước đó (nếu bạn có hỗ trợ).

4️⃣ echo
echo hello world


👉

hello world

🧪 III. TEST BIẾN MÔI TRƯỜNG
5️⃣ $HOME
echo $HOME


👉

/Users/thangveo

6️⃣ set, export, unset
set TEST=abc
echo $TEST


👉

abc

export TEST


👉 Không in gì (chỉ export)

unset TEST
echo $TEST


👉 (không in gì)

🧪 IV. TEST SINGLE QUOTE '...'
7️⃣ Không expand
echo '$HOME'


👉

$HOME

echo '*.c'


👉

*.c

🧪 V. TEST DOUBLE QUOTE "..."
8️⃣ Có expand biến
echo "$HOME"


👉

/Users/thangveo

9️⃣ Không expand wildcard
echo "*.c"


👉

*.c

🧪 VI. TEST BACKTICK `...`
🔟 Command substitution
echo `pwd`


👉

/Users/thangveo/Documents/test_BTL_HDH

echo "Thu muc hien tai la `pwd`"


👉

Thu muc hien tai la /Users/thangveo/Documents/test_BTL_HDH

🧪 VII. TEST KẾT HỢP QUOTE + BACKTICK
1️⃣1️⃣ Single quote + backtick
echo '`pwd`'


👉

`pwd`

1️⃣2️⃣ Double quote + backtick
echo "`pwd`"


👉

/Users/thangveo/Documents/test_BTL_HDH

🧪 VIII. TEST WILDCARD *
1️⃣3️⃣
ls *.c


👉

a.c  b.c  main.c

echo *.txt


👉

1.txt in.txt out.txt

🧪 IX. TEST WILDCARD ?
1️⃣4️⃣
ls ?.c


👉 (nếu có a.c, b.c)

a.c  b.c

ls main?.c


👉 (nếu có main1.c)

main1.c

🧪 X. TEST REDIRECTION
1️⃣5️⃣ >
echo hello > test.txt
cat test.txt


👉

hello

1️⃣6️⃣ >>
echo world >> test.txt
cat test.txt


👉

hello
world

1️⃣7️⃣ <
cat < test.txt


👉

hello
world

🧪 XI. TEST PIPE |
1️⃣8️⃣
ls | wc -l


👉 In ra số lượng file/thư mục.

1️⃣9️⃣
cat test.txt | wc -l


👉

2

🧪 XII. PIPE + WILDCARD
2️⃣0️⃣
ls *.c | wc -l


👉

3

🧪 XIII. PIPE + REDIRECTION
2️⃣1️⃣
ls *.c | wc -l > count.txt
cat count.txt


👉

3

🧪 XIV. CHẠY LỆNH NỀN &
2️⃣2️⃣
sleep 5 &


👉 Shell trả prompt ngay, không bị block.

echo done


👉

done

🧪 XV. TEST LỖI ĐÚNG CHUẨN
2️⃣3️⃣ Wildcard không match
ls xyz*.c


👉

ls: xyz*.c: No such file or directory
