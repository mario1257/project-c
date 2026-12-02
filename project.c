#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define SUBJECTS 5
#define NAME_LEN 50
#define ID_LEN 20
//catatan: gua mau nanti di setiap fungsi ada notenya kaya gini, buat permudah baca code sama fungsinya
typedef enum {
    A, B, C, D, E
} Grade;

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    float average;
    Grade grade;
} Student;

Student students[MAX_STUDENTS];
float scores[MAX_STUDENTS][SUBJECTS];
int studentCount = 0;

// Prototipe fungsi//marr
void showAllStudents(void);
void addStudent(void);
int isValidDigits(const char *str);
int isValidName(const char *str);
int isValidScore(float score);
float sumScores(float s[], int n);
Grade calculateGrade(float avg);
char gradeToChar(Grade g);
void clearInputBuffer(void);

int main(void) {
    int choice;

    do {
        printf("\n=== STUDENT GRADE MANAGEMENT SYSTEM ===\n");
        printf("1. Show all students in a formatted table\n");
        printf("2. Add a new student with scores for 5 subjects\n");
        printf("8. Exit\n");
        printf("Choose menu: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                showAllStudents();
                break;
            case 2:
                addStudent();
                break;
            case 8:
                printf("Exiting program.\n");
                break;
            default:
                printf("Menu belum tersedia atau pilihan tidak valid.\n");
        }
    } while (choice != 8);

    return 0;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Validasi ID: hanya digit angka (0-9) dan tidak kosong//marr
int isValidDigits(const char *str) {
    if (str[0] == '\0') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

// Validasi Nama: hanya huruf dan spasi, minimal ada 1 huruf//marr
int isValidName(const char *str) {
    int hasLetter = 0;
    if (str[0] == '\0') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalpha((unsigned char)str[i])) {
            hasLetter = 1;
        } else if (str[i] != ' ') {
            return 0;
        }
    }
    return hasLetter;
}

// Validasi Nilai: harus di antara 0 sampai 100//marr
int isValidScore(float score) {
    return (score >= 0.0f && score <= 100.0f);
}

// Fungsi rekursif untuk menjumlahkan nilai 5 mata pelajaran//marr
float sumScores(float s[], int n) {
    if (n <= 0) {
        return 0.0f;
    }
    return s[n - 1] + sumScores(s, n - 1);
}

// Menentukan grade berdasarkan rata-rata//marr
Grade calculateGrade(float avg) {
    if (avg >= 85.0f) return A;
    if (avg >= 75.0f) return B;
    if (avg >= 65.0f) return C;
    if (avg >= 50.0f) return D;
    return E;
}

// Mengubah enum Grade menjadi huruf untuk ditampilkan//marr
char gradeToChar(Grade g) {
    switch (g) {
        case A: return 'A';
        case B: return 'B';
        case C: return 'C';
        case D: return 'D';
        case E: return 'E';
        default: return 'E';
    }
}

// Menu 2: Tambah mahasiswa baru + 5 nilai + validasi//marr
void addStudent(void) {
    if (studentCount >= MAX_STUDENTS) {
        printf("\nData mahasiswa sudah penuh (maksimal %d).\n", MAX_STUDENTS);
        return;
    }

    Student newStudent;
    float newScores[SUBJECTS];

    // Input & validasi Student ID//marr
    while (1) {
        printf("Enter Student ID (digits only): ");
        if (fgets(newStudent.id, ID_LEN, stdin) != NULL) {
            newStudent.id[strcspn(newStudent.id, "\n")] = '\0';
            if (isValidDigits(newStudent.id)) {
                break;
            }
        }
        printf("Invalid ID! Gunakan angka (0-9) saja.\n");
    }

    // Input & validasi Name//marr
    while (1) {
        printf("Enter Student Name (letters only): ");
        if (fgets(newStudent.name, NAME_LEN, stdin) != NULL) {
            newStudent.name[strcspn(newStudent.name, "\n")] = '\0';
            if (isValidName(newStudent.name)) {
                break;
            }
        }
        printf("Invalid name! Gunakan huruf saja.\n");
    }

    // Input & validasi 5 nilai mata pelajaran//marr
    for (int j = 0; j < SUBJECTS; j++) {
        while (1) {
            printf("Enter score for Subject %d (0 - 100): ", j + 1);
            if (scanf("%f", &newScores[j]) == 1 && isValidScore(newScores[j])) {
                clearInputBuffer();
                break;
            }
            clearInputBuffer();
            printf("Invalid score! Masukkan angka antara 0 sampai 100.\n");
        }
    }

    // Simpan ke struct & array 2D scores, lalu hitung rata-rata & grade//marr
    students[studentCount] = newStudent;
    for (int j = 0; j < SUBJECTS; j++) {
        scores[studentCount][j] = newScores[j];
    }

    float total = sumScores(scores[studentCount], SUBJECTS);
    students[studentCount].average = total / SUBJECTS;
    students[studentCount].grade = calculateGrade(students[studentCount].average);
    studentCount++;

    printf("Student berhasil ditambahkan!\n");
}

// Menu 1: Tampilkan seluruh mahasiswa dalam tabel rapi//marr
void showAllStudents(void) {
    if (studentCount == 0) {
        printf("\nBelum ada data mahasiswa.\n");
        return;
    }

    printf("\n%-12s %-25s %-10s %-6s\n", "Student ID", "Name", "Average", "Grade");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-12s %-25s %-10.2f %-6c\n",
               students[i].id,
               students[i].name,
               students[i].average,
               gradeToChar(students[i].grade));
    }
}