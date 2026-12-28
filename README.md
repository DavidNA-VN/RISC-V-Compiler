# KPL → RV32IM | Phiên bản 3

V3 giữ cú pháp, kiểm tra kiểu và quy ước gọi hàm của V2. Mặc định là -O1.
-O0 xuất đúng mã V2, kể cả các tối ưu biểu thức vốn có trong V2. Đây là cờ
của kplc, độc lập với cờ -O2 của trình biên dịch C dùng để build kplc.

## Chạy trên Linux hoặc WSL

Cần GCC hỗ trợ C11, thư viện POSIX có open_memstream, Make và Python 3.9+.

```sh
make
./kplc tests/TestSwap.kpl swap-v2.asm -O0
./kplc tests/TestSwap.kpl swap-v3.asm -O1 -dump
diff -u swap-v2.asm swap-v3.asm
make bench
make stress
```

diff trả mã 1 khi hai file khác nhau. Mở file ASM trong RARS 1.6 hoặc dùng
Java để chạy thêm bộ kiểm thử trên RARS (jar do người dùng cung cấp).

```sh
make rars RARS_JAR=/path/to/rars1_6.jar
java -jar /path/to/rars1_6.jar nc me ic swap-v3.asm
```

make test chạy bench và tự chạy RARS khi tìm thấy JAR. make clean xóa file build.
Các lệnh make chạy từ thư mục có Makefile. Có thể mở trực tiếp demo/O0 và demo/O1
để so sánh từng cặp ASM mà chưa cần build.

## Theo dấu một chương trình

1. reader.c, charcode.c, scanner.c và token.c đọc KPL. parser.c gọi semantics.c,
   symtab.c và codegen.c theo kiểu đệ quy xuống như V2.
2. parser.c:397–405,486 đánh dấu đối tượng được lấy địa chỉ khi truyền VAR.
   codegen.c:190–198 đánh dấu đối tượng được truy cập từ scope khác.
   Cờ exposed trong symtab.h bảo vệ các ô nhớ mà mã khác có thể nhìn thấy.
3. codegen.c:296–345 giữ phần thân, gồm cả tham số và kết quả hàm. V3 dùng
   decode trong optimizer.c chuyển các dòng nội bộ do codegen sinh thành
   Ins(op,d,x,y,k). Đây là IR mức máy, không cần xây AST. Khi thêm opcode
   vào codegen cần cập nhật decode, uses/defs, printIns và tests/sim.py.
4. optimizer.c:346 optimizeBody có thể chèn thân hàm đã xử lý vào điểm gọi
   nếu tối đa 12 lệnh, tối đa 7 tham số, không có frame, nhánh, gọi hàm hay ecall.
   Không inline đệ quy. CFG có cạnh tới nhãn đích và cạnh đi tiếp khi phù hợp.
5. optimizer.c:122–191 tính liveness ngược đến điểm bất động. IN = USE hợp
   (OUT trừ DEF), OUT là hợp IN của các lệnh kế tiếp. allocate tạm coi ô nhớ
   riêng là thanh ghi ảo, lập khoảng sống gồm cả cạnh quay lui, rồi quét theo
   điểm bắt đầu. main dùng s1–s11, hàm con chỉ dùng t0–t5 còn trống suốt
   khoảng sống. Khi không cấp được thì giữ ô stack. Cách cấp phát này bổ sung
   cho bộ cấp thanh ghi tạm của V2. Mỗi thân xét tối đa 32 ô, gồm biến vô hướng,
   tham số, kết quả và spill. Mảng vẫn ở bộ nhớ.
6. optimizer.c:208–283 lan truyền hằng qua CFG. Tại điểm hợp chỉ giữ hằng
   giống nhau trên mọi đường tới. Phép toán được rút gọn theo số nguyên RV32.
   Bản sao thanh ghi được thay cục bộ tới lúc nguồn hoặc đích bị ghi đè.
7. optimizer.c:284–345 dùng lại biểu thức số học trong cùng khối, loại lệnh
   không còn kết quả sống, bỏ nhánh thừa và gộp lệnh mv. Không dùng lại kết
   quả lw qua thao tác ghi gián tiếp. Kiểm tra chia cho 0 tồn tại độc lập với
   kết quả div. Thân hàm lá có thể bỏ lưu ra và bỏ cả frame khi đủ điều kiện.
8. optimizer.c:403 trở đi duyệt đồ thị lời gọi từ main, chỉ xuất hàm tới được
   và runtime cần thiết. codegen.c:426 gọi writeProgram trước khi ghi file.

## Demo đề xuất

| KPL | Lệnh V2 → V3 | lw + sw V2 → V3 | Điểm cần chỉ ra |
|---|---:|---:|---|
| TestSwap | 52 → 28 | 21 → 8 | Hai địa chỉ vẫn được dùng. Thân Swap vào main, không còn jal, temp ở t3. |
| slice | 17 → 9 | 4 → 0 | V2 tính 2*5. V3 biết thêm y=7 và sinh li a0,17. |
| compare | 56 → 21 | 18 → 0 | Điều kiện đã biết được giải quyết lúc biên dịch. |
| example8 | 217 → 112 | 48 → 5 | Mảng 3 chiều ở stack, ba biến đếm ở s4,s5,s6. |
| common | 79 → 61 | 17 → 3 | x*y chỉ tính một lần trước khi x thay đổi. |
| inline | 53 → 6 | 20 → 0 | Chèn Square, tính ra 53 rồi bỏ hai hàm không còn được gọi. |
| fib | 49 → 40 | 18 → 18 | Đệ quy vẫn cần lưu trạng thái qua lời gọi. |

## Cách đọc benchmark.csv

make bench biên dịch hai chế độ, đối chiếu stdout với tests/golden, xác minh
-dump và từ chối 7 chương trình sai. Riêng example4 không gán kết quả hàm,
nên kiểm tra quy ước mặc định 0 của V2. sumfixed có phép gán đầy đủ.
make stress so sánh thêm 100 chương trình sinh với seed cố định, mỗi chương
trình có 3 đầu vào. Đối chiếu V2 giúp phát hiện sai khác, không chứng minh
V2 đúng cho mọi đầu vào.

- ops đếm dòng lệnh ASM tĩnh, gồm lệnh giả và runtime xuất kèm. Bỏ nhãn,
  chỉ thị và chú thích. Tổng trên 29 file là 2094 → 1380, giảm 34,1%.
- lw_sw là số lệnh lw cộng sw tĩnh, gồm cả truy cập biến, mảng, frame và
  spill. Tổng 692 → 276, giảm 60,1%. Không thể coi tất cả là spill.
- steps đếm số bước thực thi trên tests/sim.py, mỗi lệnh giả tính một bước.
  Bộ mô phỏng chỉ hỗ trợ tập lệnh và syscall do dự án sinh. Chưa xác minh bằng
  RARS trong môi trường đóng gói. Không suy ra số chu kỳ hoặc thời gian chạy.

V3 có tối ưu liên hàm giới hạn qua inline và loại hàm không tới được. Phân
tích hằng và khoảng sống vẫn theo từng thân. Chưa có SSA, phân tích alias
tổng quát, di chuyển mã bất biến ra ngoài vòng lặp hay cấp thanh ghi toàn
chương trình. Không đảm bảo mọi đầu vào đều sinh ít lệnh hơn.
