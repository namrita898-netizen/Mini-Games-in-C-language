#include<stdio.h>
#include<string.h>
#include<stdlib.h>

char returner(char name[])
{
    int max_line = 200;
    char buffer[max_line];

    FILE *file;
    file = fopen("usernames.txt", "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return '\0'; // Return a default value or handle the error accordingly
    }

    while (fscanf(file, "%s", &buffer) != NULL)
    {
        if (strcmp(buffer, name) == 0)
        {
            fscanf(file, "%s", &buffer);  
            fscanf(file, "%s", &buffer);
            int x;
            x = atoi(buffer);
            return x;

        }
    }
    fclose(file);
    return '\0'; 
}


int main()
{
	printf("%d", returner("Zafeer"));
	
	return 0;
}
