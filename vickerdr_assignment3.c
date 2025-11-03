#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>      // For reading directories
#include <sys/types.h>
#include <sys/stat.h>    // For mkdir, chmod
#include <unistd.h>      // For access()
#include <time.h>        // For random number seeding
#include <fcntl.h>       // For open()
#include <limits.h>      // For INT_MAX

// Function to find largest movies_*.csv file
char* findLargestFile() {
    DIR *dir = opendir(".");
    struct dirent *entry;
    struct stat file_stat;
    
    off_t largest_size = 0;
    char *largest_file = NULL;
    
    while ((entry = readdir(dir)) != NULL) {
        char *filename = entry->d_name;
        
        // Check if starts with "movies_"
        if (strncmp(filename, "movies_", 7) != 0) {
            continue;
        }
        
        // Check if ends with ".csv"
        int len = strlen(filename);
        if (len <= 4 || strcmp(filename + len - 4, ".csv") != 0) {
            continue;
        }
        
        // Get file size
        stat(filename, &file_stat);
        
        // Check if this is the largest so far
        if (file_stat.st_size > largest_size) {
            largest_size = file_stat.st_size;
            
            // Allocate memory and copy filename
            if (largest_file != NULL) {
                free(largest_file);
            }
            largest_file = malloc(strlen(filename) + 1);
            strcpy(largest_file, filename);
        }
    }
    
    closedir(dir);
    return largest_file;
}

// Function to find smallest movies_*.csv file
char* findSmallestFile() {
    DIR *dir = opendir(".");
    struct dirent *entry;
    struct stat file_stat;
    
    off_t smallest_size = INT_MAX;  // Start with very large number
    char *smallest_file = NULL;
    
    while ((entry = readdir(dir)) != NULL) {
        char *filename = entry->d_name;
        
        // Check if starts with "movies_"
        if (strncmp(filename, "movies_", 7) != 0) {
            continue;
        }
        
        // Check if ends with ".csv"
        int len = strlen(filename);
        if (len <= 4 || strcmp(filename + len - 4, ".csv") != 0) {
            continue;
        }
        
        // Get file size
        stat(filename, &file_stat);
        
        // Check if this is the smallest so far
        if (file_stat.st_size < smallest_size) {
            smallest_size = file_stat.st_size;
            
            if (smallest_file != NULL) {
                free(smallest_file);
            }
            smallest_file = malloc(strlen(filename) + 1);
            strcpy(smallest_file, filename);
        }
    }
    
    closedir(dir);
    return smallest_file;
}

// Function to handle file selection menu
char* selectFile() {
    int choice;
    char *filename = NULL;
    
    while (1) {
        printf("\nWhich file you want to process?\n");
        printf("Enter 1 to pick the largest file\n");
        printf("Enter 2 to pick the smallest file\n");
        printf("Enter 3 to specify the name of a file\n\n");
        printf("Enter a choice from 1 to 3: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            filename = findLargestFile();
            break;
        }
        else if (choice == 2) {
            filename = findSmallestFile();
            break;
        }
        else if (choice == 3) {
            char input[256];
            printf("Enter the complete file name: ");
            scanf("%s", input);
            
            // Check if file exists
            if (access(input, F_OK) == 0) {
                filename = malloc(strlen(input) + 1);
                strcpy(filename, input);
                break;
            } else {
                printf("The file %s was not found. Try again\n", input);
            }
        }
        else {
            printf("You entered an incorrect choice. Try again.\n");
        }
    }
    
    return filename;
}
// Function to process the CSV file
void processFile(char *filename) {
    // Step 1: Create directory with random number
    char dirname[256];
    int randomNum = random() % 100000;  // 0 to 99999
    do {
        randomNum = random() % 100000;
        sprintf(dirname, "vickerdr.movies.%d", randomNum);
    } while (access(dirname, F_OK) == 0);  // While directory exists, try again
    
    mkdir(dirname, 0750);
    chmod(dirname, 0750);
    
    printf("Created directory with name %s\n", dirname);
    
     // Open and read the CSV file
    FILE *csvFile = fopen(filename, "r");
    if (csvFile == NULL) {
        printf("Error opening file\n");
        return;
    }
    
    char *line = NULL;
    size_t len = 0;
    
    // Skip header line
    getline(&line, &len, csvFile);
    
    // Step 3: Process each movie
    while (getline(&line, &len, csvFile) != -1) {
        // Remove newline
        line[strcspn(line, "\n")] = '\0';
        
        // Parse the line
        char *saveptr;
        
        // Get title
        char *title = strtok_r(line, ",", &saveptr);
        
        // Get year
        char *yearStr = strtok_r(NULL, ",", &saveptr);
        int year = atoi(yearStr);
        
        //  don't think we need languages or rating for this assignment
        
        // Step 4: Write to the year file
        char filepath[512];
        sprintf(filepath, "%s/%d.txt", dirname, year);
        
        // Open file in append mode (creates if doesn't exist)
        FILE *yearFile = fopen(filepath, "a");
        if (yearFile != NULL) {
            fprintf(yearFile, "%s\n", title);
            fclose(yearFile);
            
            // Set permissions on the file
            chmod(filepath, 0640);  // rw-r-----
        }
    }
    
    free(line);
    fclose(csvFile);
}

// Main function
int main() {
    int choice;
    
    // Seed random number generator
    srandom(time(NULL));
    
    while (1) {
        // Display main menu
        printf("\n1. Select file to process\n");
        printf("2. Exit the program\n\n");
        printf("Enter a choice 1 or 2: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
        // Get filename from user
        char *filename = selectFile();
        
        if (filename != NULL) {
            printf("Now processing the chosen file named %s\n", filename);
            
            processFile(filename);  
            
            free(filename);
        }
    }
        else if (choice == 2) {
            break;  // Exit

        }
        else {
            printf("You entered an incorrect choice. Try again.\n");
        }
    }
    
    return 0;
}
