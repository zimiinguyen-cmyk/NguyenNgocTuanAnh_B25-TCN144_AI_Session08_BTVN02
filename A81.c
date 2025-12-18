#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

int main() {
    struct Student students[3] = {
        {1, "iamnoahh", 22, 3.45},
        {2, "ffrerelll", 17, 3.80},
        {3, "Thah An Chay", 20, 3.20}
    };

    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           | Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");

    for (int i = 0; i < 3; i++) {
        printf("| %-2d | %-14s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+----+----------------+-----+------+\n");

    return 0;
}

void inputStudents(struct Student students[], int *n) {
    int i;
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", n);
    if (*n > 5) *n = 5;
    for (i = 0; i < *n; i++) {
        printf("Nhap thong tin sinh vien thu %d (ID Name Age GPA):\n", i + 1);
        scanf("%d %s %d %f", &students[i].id, students[i].name, &students[i].age, &students[i].gpa);
    }
}

void printStudents(struct Student students[], int n) {
    int i;
    printf("ID   Name           Age   GPA\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-14s %-5d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}
c:\Users\ngoin\A81.c
int main() {
    struct Student students[5];
    int n;

    inputStudents(students, &n);
    printf("\n");
    printStudents(students, n);

    return 0;
// Hàm lưu danh sách sinh viên vào file students.txt
void saveToFile(struct Student students[], int n) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Không thể mở file để ghi!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d %s %d %.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(fp);
}

// Hàm đọc danh sách sinh viên từ file students.txt
int loadFromFile(struct Student students[], int *n) {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Không thể mở file để đọc!\n");
        return 0;
    }
    int count = 0;
    while (fscanf(fp, "%d %s %d %f", &students[count].id, students[count].name, &students[count].age, &students[count].gpa) == 4) {
        count++;
        if (count >= 5) break;
    }
    fclose(fp);
    *n = count;
    return count;
}

// Ví dụ sử dụng đọc và in danh sách từ file
void printStudentsFromFile() {
    struct Student students[5];
    int n = 0;
    if (loadFromFile(students, &n)) {
        printf("\nDanh sách đọc từ file:\n\n");
        for (int i = 0; i < n; i++) {
            printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
        }
    }

/**
 * Tìm kiếm sinh viên theo ID.
 *
 * Hàm này thực hiện nhập vào một ID từ bàn phím,
 * tìm kiếm sinh viên trong danh sách theo ID đó,
 * và in ra thông tin sinh viên nếu tìm thấy.
 * Nếu không tìm thấy, in ra thông báo "Không tìm thấy".
 *
 * @param students Mảng các sinh viên.
 * @param n Số lượng sinh viên trong danh sách.
 */
void searchStudentById(struct Student students[], int n) {
    int searchId;
    printf("\nNhập ID cần tìm: ");
    scanf("%d", &searchId);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (students[i].id == searchId) {
            printf("\nKết quả tìm kiếm:\n");
            printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
                    students[i].id, students[i].name, students[i].age, students[i].gpa);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Không tìm thấy\n");
    }
}

/*
Test case cho hàm searchStudentById:

// Giả sử có 3 sinh viên:
struct Student students[3] = {
    {1, "An", 20, 8.0},
    {2, "Bình", 21, 7.5},
    {3, "Chi", 19, 9.0},
};
int n = 3;

// 1. ID tồn tại
Input: 2
Output:
Kết quả tìm kiếm:
ID: 2, Name: Bình, Age: 21, GPA: 7.5

// 2. ID không tồn tại
Input: 5
Output:
Không tìm thấy

// 3. ID âm
Input: -3
Output:
Không tìm thấy
*/
// Hàm tính GPA trung bình của lớp
float calculateAverageGPA(struct Student students[], int n) {
    if (n == 0) {
        return 0.0;
    }
    float totalGPA = 0;
    for (int i = 0; i < n; i++) {
        totalGPA += students[i].gpa;
    }
    return totalGPA / n;
}

// Sinh 10 sinh viên giả lập với GPA khác nhau để kiểm thử
void testAverageGPA() {
    struct Student students[10] = {
        {1, "Lan",    20, 8.5},
        {2, "Minh",   21, 7.0},
        {3, "Nam",    22, 9.0},
        {4, "Binh",   20, 8.0},
        {5, "An",     20, 10.0},
        {6, "Hoang",  23, 7.5},
        {7, "Dao",    21, 8.2},
        {8, "Hoa",    22, 7.8},
        {9, "Tuan",   19, 8.4},
        {10,"Quang",  20, 8.0}
    };
    int n = 10;

    float avgGPA = calculateAverageGPA(students, n);
    printf("\nGPA trung bình của lớp là: %.2f\n", avgGPA);
}

// Test case: danh sách rỗng
void testAverageGPAEmpty() {
    struct Student students[1];
    int n = 0;
    float avgGPA = calculateAverageGPA(students, n);
    printf("\nGPA trung bình của lớp là: %.2f\n", avgGPA);
}

/*
Test case kiểm thử hàm calculateAverageGPA:

1. Danh sách 10 sinh viên:
GPA trung bình của lớp là: 8.25

2. Danh sách rỗng:
GPA trung bình của lớp là: 0.00

Cách chạy kiểm thử:
Gọi testAverageGPA();
Gọi testAverageGPAEmpty();
*/
// Hàm sắp xếp danh sách sinh viên theo GPA giảm dần bằng thuật toán selection sort
// Giải thích: Ta duyệt qua từng phần tử của mảng, tại mỗi vị trí sẽ tìm sinh viên có GPA lớn nhất ở phần còn lại để hoán đổi về vị trí hiện tại.
// Lặp lại cho đến hết danh sách.
// Ưu tiên selection sort vì dễ code, dễ minh họa cho sinh viên.

void sortStudentsByGPA(struct Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[max_idx].gpa) {
                max_idx = j;
            }
        }
        // Hoán đổi sinh viên ở vị trí i và max_idx
        if (max_idx != i) {
            struct Student temp = students[i];
            students[i] = students[max_idx];
            students[max_idx] = temp;
        }
    }
}

// Hàm in danh sách sinh viên
void printStudents(struct Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Test case 1: GPA bằng nhau
void testSort_SameGPA() {
    printf("\nTest case: GPA bằng nhau\n");
    struct Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 8.0},
        {3, "Chi", 19, 8.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

// Test case 2: GPA tăng dần sẵn
void testSort_IncreasingGPA() {
    printf("\nTest case: GPA tăng dần sẵn\n");
    struct Student students[3] = {
        {1, "An", 20, 7.5},
        {2, "Bình", 21, 8.0},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

// Test case 3: GPA ngẫu nhiên
void testSort_RandomGPA() {
    printf("\nTest case: GPA ngẫu nhiên\n");
    struct Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Bình", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    int n = 3;
    sortStudentsByGPA(students, n);
    printStudents(students, n);
}

/*
Ví dụ output mong muốn cho testSort_RandomGPA (và cả các test khác):
Danh sách sau khi sắp xếp:
3 Chi 19 9.0
1 An 20 8.0
2 Bình 21 7.5
*/
/*
    Bước 1: Sinh dữ liệu giả lập cho 3 lớp học và ghi ra 3 file: classA.txt, classB.txt, classC.txt
*/

void generateSampleData() {
    FILE *fA = fopen("classA.txt", "w");
    FILE *fB = fopen("classB.txt", "w");
    FILE *fC = fopen("classC.txt", "w");
    if (fA && fB && fC) {
        // classA
        fprintf(fA, "1 An 20 8.0\n");
        fprintf(fA, "2 Bình 21 7.5\n");
        fprintf(fA, "3 Chi 19 9.0\n");

        // classB
        fprintf(fB, "1 Hoa 20 7.2\n");
        fprintf(fB, "2 Minh 22 8.4\n");
        fprintf(fB, "3 Văn 18 6.8\n");

        // classC
        fprintf(fC, "1 Huy 20 6.6\n");
        fprintf(fC, "2 Lan 21 7.7\n");
        fprintf(fC, "3 Phát 23 8.1\n");
    }
    if (fA) fclose(fA);
    if (fB) fclose(fB);
    if (fC) fclose(fC);
}

/*
    Bước 2: Đọc dữ liệu sinh viên từ file người dùng nhập tên (ví dụ: classA.txt)
    - Yêu cầu nhập tên file
    - Đọc các dòng từ file, lưu vào mảng struct Student
    - In ra danh sách sinh viên đã đọc
*/
void readStudentsFromFile(const char *filename, struct Student *students, int *n) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Không thể mở file %s\n", filename);
        *n = 0;
        return;
    }
    int id, age;
    float gpa;
    char name[100];
    *n = 0;
    while (fscanf(f, "%d %s %d %f", &id, name, &age, &gpa) == 4) {
        students[*n].id = id;
        strcpy(students[*n].name, name);
        students[*n].age = age;
        students[*n].gpa = gpa;
        (*n)++;
    }
    fclose(f);
}

int main() {
    // Bước 1: Sinh dữ liệu giả lập cho 3 lớp học
    // (Chỉ cần chạy lần đầu hoặc khi muốn tạo lại dữ liệu)
    generateSampleData();

    // Bước 2: Nhập tên file để đọc dữ liệu tương ứng lớp học
    char fileName[100];
    printf("\nNhập tên file: ");
    scanf("%s", fileName);

    // Bước 3: Đọc dữ liệu từ file vừa nhập, lưu vào mảng students
    struct Student students[100];
    int n = 0;
    readStudentsFromFile(fileName, students, &n);

    // Bước 4: In ra kết quả danh sách sinh viên lớp được chọn
    if (n > 0) {
        printf("\nDanh sách sinh viên %s:\n", fileName);
        for (int i = 0; i < n; i++) {
            printf("%d %s %d %.1f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
        }
    } else {
        printf("Không có dữ liệu sinh viên để hiển thị.\n");
    }
    return 0;
}
