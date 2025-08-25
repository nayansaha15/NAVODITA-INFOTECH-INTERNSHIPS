#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>     // _mkdir, _rmdir
#include <windows.h>    // For FindFirstFile, FindNextFile
#include <sys/stat.h>   // for _stat

// -------- Utility: Check if directory exists --------
int directory_exists(const char *path) {
    struct _stat info;
    if (_stat(path, &info) != 0)
        return 0; // does not exist
    return (info.st_mode & _S_IFDIR) != 0; // is directory
}

// -------- Utility: Create nested directories --------
int create_nested_directories(const char *path) {
    char temp[300];
    char *p = NULL;

    // Copy path into temp
    snprintf(temp, sizeof(temp), "%s", path);

    // If path ends with slash, remove it
    size_t len = strlen(temp);
    if (temp[len - 1] == '\\' || temp[len - 1] == '/')
        temp[len - 1] = '\0';

    // Create each subdirectory in path
    for (p = temp + 1; *p; p++) {
        if (*p == '\\' || *p == '/') {
            *p = '\0';
            _mkdir(temp); // Create subdir
            *p = '\\';
        }
    }
    return _mkdir(temp); // Final directory
}

// -------- File Operations --------
void create_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp) {
        printf("File created successfully: %s\n", filename);
        fclose(fp);
    } else {
        printf("Error creating file: %s\n", filename);
    }
}

void create_file_in_dir(const char *dir, const char *filename) {
    char filepath[300];

    // Create directory (including nested)
    if (!directory_exists(dir)) {
        if (create_nested_directories(dir) != 0 && !directory_exists(dir)) {
            printf("Error creating directory: %s\n", dir);
            return;
        }
    }

    // Handle trailing slash
    if (dir[strlen(dir) - 1] == '\\' || dir[strlen(dir) - 1] == '/')
        sprintf(filepath, "%s%s", dir, filename);
    else
        sprintf(filepath, "%s\\%s", dir, filename);

    FILE *fp = fopen(filepath, "w");
    if (fp) {
        printf("File created successfully at: %s\n", filepath);
        fclose(fp);
    } else {
        printf("Error creating file at: %s\n", filepath);
    }
}

void read_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char ch;
    if (fp) {
        while ((ch = fgetc(fp)) != EOF)
            putchar(ch);
        fclose(fp);
    } else {
        printf("Error opening file.\n");
    }
}

void update_file(const char *filename) {
    FILE *fp = fopen(filename, "a");
    char text[256];
    if (fp) {
        printf("Enter text to append: ");
        getchar(); // clear buffer
        fgets(text, sizeof(text), stdin);
        fprintf(fp, "%s", text);
        fclose(fp);
        printf("File updated successfully.\n");
    } else {
        printf("Error opening file.\n");
    }
}

void delete_file(const char *filename) {
    if (remove(filename) == 0)
        printf("File deleted successfully.\n");
    else
        printf("Error deleting file.\n");
}

// -------- Directory Operations --------
void create_directory(const char *dirname) {
    if (_mkdir(dirname) == 0)
        printf("Directory created successfully: %s\n", dirname);
    else
        printf("Error creating directory (it may already exist).\n");
}

void delete_directory(const char *dirname) {
    if (_rmdir(dirname) == 0)
        printf("Directory deleted successfully: %s\n", dirname);
    else
        printf("Error deleting directory (it may not be empty).\n");
}

void list_files(const char *path) {
    char searchPath[300];
    sprintf(searchPath, "%s\\*", path);

    WIN32_FIND_DATA findFileData;
    HANDLE hFind = FindFirstFile(searchPath, &findFileData);

    if (hFind == INVALID_HANDLE_VALUE) {
        printf("No files found or invalid path.\n");
        return;
    }

    do {
        printf("%s\n", findFileData.cFileName);
    } while (FindNextFile(hFind, &findFileData));

    FindClose(hFind);
}

// -------- Main Menu --------
int main() {
    int choice;
    char name[260];
    char path[260];

    while (1) {
        printf("\n==== FILE MANAGEMENT SYSTEM ====\n");
        printf("1. Create File in Current Directory\n");
        printf("2. Read File\n");
        printf("3. Update File (Append)\n");
        printf("4. Delete File\n");
        printf("5. Create Directory\n");
        printf("6. Delete Directory\n");
        printf("7. List Files in Directory\n");
        printf("8. Create File in Specific Directory (with auto folder creation)\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", name);
                create_file(name);
                break;

            case 2:
                printf("Enter file name: ");
                scanf("%s", name);
                read_file(name);
                break;

            case 3:
                printf("Enter file name: ");
                scanf("%s", name);
                update_file(name);
                break;

            case 4:
                printf("Enter file name: ");
                scanf("%s", name);
                delete_file(name);
                break;

            case 5:
                printf("Enter directory name: ");
                scanf("%s", name);
                create_directory(name);
                break;

            case 6:
                printf("Enter directory name: ");
                scanf("%s", name);
                delete_directory(name);
                break;

            case 7:
                printf("Enter directory path: ");
                scanf("%s", path);
                list_files(path);
                break;

            case 8:
                printf("Enter directory path: ");
                scanf("%s", path);
                printf("Enter file name: ");
                scanf("%s", name);
                create_file_in_dir(path, name);
                break;

            case 9:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
