# Dùng để mở dự án bằng Visual Studio 2022 (File > Open > Folder) hoặc CLion.
# Trên Windows dùng build.bat là đủ; CMake chỉ để có nút ▶ Run trong IDE.
cmake_minimum_required(VERSION 3.15)
project(De5QuickSort CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8 /W3 /wd4267 /wd4244)   # bỏ cảnh báo đổi size_t -> int
    set(BIG_STACK /STACK:536870912)      # đệ quy sâu (chốt cố định trên dãy đã sắp)
else()
    set(BIG_STACK -Wl,--stack,536870912)
    if(NOT WIN32)
        set(BIG_STACK "")
    endif()
endif()

# Chương trình chính: đọc input/*.txt, chạy mọi trường hợp, ghi output/*.txt
add_executable(main src/main.cpp)
target_link_options(main PRIVATE ${BIG_STACK})   # dãy 5000 số đã sắp: đệ quy sâu 5000 tầng

# Công cụ phụ: ghi từng bước cho giao diện web (web/data) và output/tung_buoc/
add_executable(ghi_buoc src/ghi_buoc/ghi_buoc.cpp)
target_link_options(ghi_buoc PRIVATE ${BIG_STACK})

# Đo thời gian và đếm phép toán (đọc tests/*.txt)
add_executable(bench_time src/bench.cpp)
target_compile_definitions(bench_time PRIVATE MODE_TIME)
target_link_options(bench_time PRIVATE ${BIG_STACK})
add_executable(bench_count src/bench.cpp)
target_compile_definitions(bench_count PRIVATE MODE_COUNT)
target_link_options(bench_count PRIVATE ${BIG_STACK})

# Sinh lại 32 tệp dữ liệu trong tests/
add_executable(gen_data tests/gen_data.cpp)
