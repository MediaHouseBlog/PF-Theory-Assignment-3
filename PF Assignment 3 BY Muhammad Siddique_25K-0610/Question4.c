#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int score;
    int lastAccess;
};

void addBook(struct Book *shelf, int capacity, int *currentSize, int id, int score, int *timer) {
    int i;
    int index = -1;

    for (i = 0; i < capacity; i++) {
        if (shelf[i].id == id) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        shelf[index].score = score;
        shelf[index].lastAccess = *timer;
    } else {
        if (*currentSize < capacity) {
            shelf[*currentSize].id = id;
            shelf[*currentSize].score = score;
            shelf[*currentSize].lastAccess = *timer;
            (*currentSize)++;
        } else {
            int lruIndex = 0;
            int minTime = shelf[0].lastAccess;

            for (i = 1; i < capacity; i++) {
                if (shelf[i].lastAccess < minTime) {
                    minTime = shelf[i].lastAccess;
                    lruIndex = i;
                }
            }

            shelf[lruIndex].id = id;
            shelf[lruIndex].score = score;
            shelf[lruIndex].lastAccess = *timer;
        }
    }
    (*timer)++;
}

void accessBook(struct Book *shelf, int capacity, int id, int *timer) {
    int i;
    int index = -1;

    for (i = 0; i < capacity; i++) {
        if (shelf[i].id == id) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        printf("%d\n", shelf[index].score);
        shelf[index].lastAccess = *timer;
        (*timer)++;
    } else {
        printf("-1\n");
    }
}

int main() {
    int capacity, q, i;
    
    scanf("%d %d", &capacity, &q);

    struct Book shelf[capacity];
    int currentSize = 0;
    int timer = 0;

    for (i = 0; i < capacity; i++) {
        shelf[i].id = -1;
    }

    for (i = 0; i < q; i++) {
        char type[10];
        scanf("%s", type);

        if (strcmp(type, "ADD") == 0) {
            int id, score;
            scanf("%d %d", &id, &score);
            addBook(shelf, capacity, &currentSize, id, score, &timer);
        } else if (strcmp(type, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);
            accessBook(shelf, capacity, id, &timer);
        }
    }
    return 0;
}
