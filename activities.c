#include "headers.h"

int count_processes(Process *head)
{
    int count = 0;
    while (head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

Process **make_array_from_list(Process *head, int count)
{
    Process **array = (Process **)malloc(count * sizeof(Process *));
    Process *current = head;
    int index = 0;

    while (current != NULL)
    {
        array[index++] = current;
        current = current->next;
    }

    return array;
}

int compare_processes(const void *a, const void *b)
{
    Process *processA = *(Process **)a;
    Process *processB = *(Process **)b;
    return strcmp(processA->command, processB->command);
}

void activities()
{
    int count = count_processes(process_list);
    if (count == 0)
    {
        printf("No processes currently running!\n");
    }
    Process **array = make_array_from_list(process_list, count);
    qsort(array, count, sizeof(Process *), compare_processes);
    for (int i = 0; i < count; i++)
    {
        Process *p = array[i];
        char *state = (char *)malloc(sizeof(char) * 10);
        if (p->state == true)
        {
            strcpy(state, "Running");
        }
        else
        {
            strcpy(state, "Stopped");
        }
        printf("%d : %s - %s\n", p->pid, p->command, state);
        free(state);
    }
    free(array);
}
