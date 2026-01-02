#include "headers.h"

void reveal(int n, char *args[])
{
    char *address = (char *)malloc(sizeof(char) * MAX_L);
    int temp_a = 0;
    int temp_l = 0;
    strcpy(address, ".");
    for (int i = 1; i < n; i++)
    {
        if (args[i][0] != '-' || strcmp("-", args[i]) == 0)
        {
            strcpy(address, args[i]);
        }
        else if (strcmp(args[i], "-a") == 0)
        {
            temp_a = 1;
        }
        else if (strcmp(args[i], "-l") == 0)
        {
            temp_l = 1;
        }
        else if (strcmp(args[i], "-la") == 0 || strcmp(args[i], "-al") == 0)
        {
            temp_a = 1;
            temp_l = 1;
        }
        else if (strstr(args[i], "la") || strstr(args[i], "al"))
        {
            temp_a = 1;
            temp_l = 1;
        }
    }
    address = convert_path(address);
    // printf("%s\n", address);
    if (Is_Valid(address))
    {
        print_list(address, temp_a, temp_l);
        return;
    }
    else
    {
        printf("Invalid path!\n");
        return;
    }
}

char *convert_path(char *add)
{
    if (add[0] == '~')
    {
        if (strcmp(add, "~") == 0)
        {
            return HOME_DIR;
        }
        if (add[1] == '/')
        {
            add = add + 2;
            char *temp = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp, HOME_DIR);
            strcat(temp, "/");
            strcat(temp, add);
            return temp;
        }
    }
    if (add[0] == '-')
    {
        if (strcmp(add, "-") == 0)
        {
            return PREV_DIR;
        }
        if (add[1] == '/')
        {
            add = add + 2;
            char *temp = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp, PREV_DIR);
            strcat(temp, "/");
            strcat(temp, add);
            return temp;
        }
    }
    if (add[0] == '.')
    {
        if (strcmp(add, ".") == 0)
        {
            return CURR_DIR;
        }
        if (add[1] == '/')
        {
            // printf("---");
            add = add + 2;
            char *temp = (char *)malloc(sizeof(char) * MAX_L);
            strcpy(temp, CURR_DIR);
            strcat(temp, "/");
            strcat(temp, add);
            return temp;
        }
    }
    if (strcmp(add, "..") == 0)
    {
        strcpy(add, CURR_DIR);
        char *last_slash = strrchr(add, '/');
        if (last_slash != NULL)
        {
            *last_slash = '\0';
        }
        return add;
    }
    if (add[0] == '/')
    {
        return add;
    }
    char *temp_dir = (char *)malloc(MAX_L * sizeof(char));
    strcpy(temp_dir, CURR_DIR);
    strcat(temp_dir, "/");
    strcat(temp_dir, add);
    return temp_dir;
}

int compare(const void *a, const void *b)
{
    return strcmp(*(const char **)a, *(const char **)b);
}

int is_directory(const char *path)
{
    struct stat st;
    if (stat(path, &st) == 0)
    {
        return S_ISDIR(st.st_mode);
    }
    return 0;
}

char *generate_string(char *file_name, int l)
{
    struct stat file;
    char *result = (char *)malloc(sizeof(char *) * MAX_L);
    if (stat(file_name, &file) == -1)
    {
        perror("stat");
        return NULL;
    }
    result[0] = '\0';
    if (l)
    {
        snprintf(result + strlen(result), MAX_L - strlen(result), (S_ISDIR(file.st_mode)) ? "d" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IRUSR) ? "r" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IWUSR) ? "w" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IXUSR) ? "x" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IRGRP) ? "r" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IWGRP) ? "w" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IXGRP) ? "x" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IROTH) ? "r" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IWOTH) ? "w" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), (file.st_mode & S_IXOTH) ? "x" : "-");
        snprintf(result + strlen(result), MAX_L - strlen(result), " %ld", (long)file.st_nlink);
        struct passwd *pw = getpwuid(file.st_uid);
        struct group *gr = getgrgid(file.st_gid);
        if (pw)
        {
            snprintf(result + strlen(result), MAX_L - strlen(result), " %s", pw->pw_name);
        }
        else
        {
            snprintf(result + strlen(result), MAX_L - strlen(result), " %d", file.st_uid);
        }
        if (gr)
        {
            snprintf(result + strlen(result), MAX_L - strlen(result), " %s", gr->gr_name);
        }
        else
        {
            snprintf(result + strlen(result), MAX_L - strlen(result), " %d", file.st_gid);
        }
        snprintf(result + strlen(result), MAX_L - strlen(result), " %5ld", (long)file.st_size);
        char mtime[80];
        strftime(mtime, sizeof(mtime), "%b %d %H:%M", localtime(&file.st_mtime));
        snprintf(result + strlen(result), MAX_L - strlen(result), " %s", mtime);
        snprintf(result + strlen(result), MAX_L - strlen(result), " %s", file_name);
    }
    return result;
}

void print_list(char *path, int a, int l)
{
    DIR *D = opendir(path);
    if (D == NULL)
    {
        perror("Reveal");
        return;
    }
    char *files[MAX_L];
    struct dirent *d;
    int count = 0;
    while ((d = readdir(D)) != NULL)
    {
        if (a == 0 && d->d_name[0] == '.')
        {
            continue;
        }
        files[count] = strdup(d->d_name);
        count++;
    }
    qsort(files, count, sizeof(char *), compare);
    struct stat file;
    char temp_path[MAX_L];
    char *result;
    for (int i = 0; i < count; i++)
    {
        snprintf(temp_path, sizeof(temp_path), "%s/%s", path, files[i]);
        result = generate_string(temp_path, l);
        if (stat(temp_path, &file) == -1)
        {
            perror("stat");
            continue;
        }
        if (l)
        {
            result = generate_string(temp_path, l);
            if (is_directory(temp_path))
            {
                printf(" \033[34m%s/\033[0m\n", result);
            }
            else if (file.st_mode & S_IXUSR)
            {
                printf(" \033[32m%s*\033[0m\n", result);
            }
            else
            {
                printf(" %s\n", result);
            }
        }
        else
        {
            if (is_directory(temp_path))
            {
                printf(" \033[34m%s/\033[0m\n", files[i]);
            }
            else if (file.st_mode & S_IXUSR)
            {
                printf(" \033[32m%s*\033[0m\n", files[i]);
            }
            else
            {
                printf(" %s\n", files[i]);
            }
        }
    }
    closedir(D);
    if (l != 0)
    {
        printf("\n");
    }
}