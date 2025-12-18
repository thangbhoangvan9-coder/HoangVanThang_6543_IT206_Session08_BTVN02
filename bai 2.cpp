#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

static void printStudents(const Student students[], int n) {
    printf("+------+------------------------------+-----+------+\n");
    printf("| %-4s | %-28s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+------+------------------------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-28s | %-3d | %4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+------+------------------------------+-----+------+\n");
}

static int saveToFile(const Student students[], int n) {
    FILE *f = fopen("students.txt", "w");
    if (!f) return 0;

    fprintf(f, "+------+------------------------------+-----+------+\n");
    fprintf(f, "| %-4s | %-28s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "+------+------------------------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "| %-4d | %-28s | %-3d | %4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fprintf(f, "+------+------------------------------+-----+------+\n");
    fclose(f);
    return 1;
}

static void readLine(char *buf, int bufSize) {
    if (!fgets(buf, bufSize, stdin)) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
}

static void inputStudent(Student *s, int index) {
    printf("Nhap thong tin sinh vien thu %d:\n", index + 1);

    printf("  ID: ");
    scanf("%d", &s->id);
    getchar(); // remove trailing '\n' after scanf

    printf("  Name: ");
    readLine(s->name, (int)sizeof(s->name));

    printf("  Age: ");
    scanf("%d", &s->age);

    printf("  GPA: ");
    scanf("%f", &s->gpa);
    getchar(); // remove trailing '\n' after scanf
}

int main(void) {
    const int MAX = 5;
    Student students[MAX];
    int n;

    do {
        printf("Nhap so luong sinh vien (1..5): ");
        if (scanf("%d", &n) != 1) return 0;
        getchar(); // eat '\n'
    } while (n < 1 || n > MAX);

    for (int i = 0; i < n; i++) {
        inputStudent(&students[i], i);
    }

    printf("\nDANH SACH SINH VIEN:\n");
    printStudents(students, n);

    if (saveToFile(students, n)) {
        printf("Da luu danh sach vao file students.txt\n");
    } else {
        printf("Khong the mo file students.txt de ghi.\n");
    }
    return 0;
}
