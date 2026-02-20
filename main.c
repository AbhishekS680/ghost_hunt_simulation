#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"
#include "helpers.h"
#include <pthread.h>
#include "house.h"
#include "ghost.h"
#include "hunter.h"
#include <stdbool.h>

int main() {

    /*
    1. Initialize a House structure.
    2. Populate the House with rooms using the provided helper function.
    3. Initialize all of the ghost data and hunters.
    4. Create threads for the ghost and each hunter.
    5. Wait for all threads to complete.
    6. Print final results to the console:
         - Type of ghost encountered.
         - The reason that each hunter exited
         - The evidence collected by each hunter and which ghost is represented by that evidence.
    7. Clean up all dynamically allocated resources and call sem_destroy() on all semaphores.
    */

    
    struct House house;
    house_init(&house);
    house_populate_rooms(&house);

    ghost_init(&house);

    char hunter_name[MAX_HUNTER_NAME];
    int id;

    printf("======================================\n");
    printf("Willow House Investigation\n");
    printf("======================================\n");
    printf("Enter hunters one at a time. Type 'done' as the name to finish.\n");

    while (true) {
        printf("Enter hunter name (max 63 characters) or 'done' to finish: ");
        scanf("%s", hunter_name);

        if (strcmp(hunter_name, "done") == 0) { // If the strings are the same it returns 0 with strcmp
            if (house.hunters.count > 0) {
                break;
            } else {
                printf("Please enter at least one hunter.\n");
                continue;
            }
        }

        printf("Enter hunter ID (integer): ");
        scanf("%d", &id);

        while (getchar() != '\n'); // clears the input buffer
        hunter_init(&house, hunter_name, id);
    }

    pthread_t ghost_thread;
    pthread_create(&ghost_thread, NULL, ghost_thread_function, &house.ghost); // No pointer needed since there is one ghost

    int hunters_count = house.hunters.count;
    pthread_t* hunter_threads = malloc(sizeof(pthread_t) * hunters_count); // Make a pointer since we don't know the amount of hunters

    for (int i = 0; i < hunters_count; i++) {
        struct Hunter* hunter = house.hunters.hunters[i];
        pthread_create(&hunter_threads[i], NULL, hunter_thread_function, hunter);
    }

    pthread_join(ghost_thread, NULL); // makes sure you wait for threads

    for (int i = 0; i < hunters_count; i++) {
        pthread_join(hunter_threads[i], NULL);
    }

    free(hunter_threads);

    printf("======================================\n");
    printf("Investigation Results:\n");
    printf("======================================\n");

    int successful_hunters = 0;

    for (int i = 0; i < house.hunters.count; i++) {
        struct Hunter* hunter = house.hunters.hunters[i];

        char* reason;
        char* result;

        if (hunter->exit_reason == LR_AFRAID) {
            reason = "afraid";
            result = "\033[31m\u2718\033[0m";
        } else if (hunter->exit_reason == LR_BORED) {
            reason = "boredom";
            result = "\033[31m\u2718\033[0m";
        } else {
            reason = "evidence";
            result = "\033[32m\u2714\033[0m";
            successful_hunters++;
        }

        printf("[%s] Hunter %s (ID %d) exited because of [%s] (bored=%d fear=%d).\n", result, hunter->name, hunter->id, reason, hunter->boredom, hunter->fear);
    }

    printf("\nShared Case File Checklist:\n");
    EvidenceByte evidence = house.casefile.collected;

    const char* yes = "\033[32m\u2714\033[0m"; // green checkmark
    const char* no = "\033[31m\u2718\033[0m"; // red x

    // Will be using the ternary operator to compact if/else
    printf("- [%s] emf\n", (evidence & EV_EMF) ? yes : no);
    printf("- [%s] orbs\n", (evidence & EV_ORBS) ? yes : no);
    printf("- [%s] radio\n", (evidence & EV_RADIO) ? yes : no);
    printf("- [%s] temp\n", (evidence & EV_TEMPERATURE) ? yes : no);
    printf("- [%s] fingerprints\n", (evidence & EV_FINGERPRINTS) ? yes : no);
    printf("- [%s] writing\n", (evidence & EV_WRITING) ? yes : no);
    printf("- [%s] infrared\n", (evidence & EV_INFRARED) ? yes : no);

    printf("\nVictory Results:\n");
    printf("--------------------------------------\n");
    printf("- Hunters exited after identifying the ghost: %d/%d\n", successful_hunters, house.hunters.count);

    const char* ghost_string = ghost_to_string(house.ghost.type);

    if (successful_hunters > 0) {
        printf("- Ghost Guess: %s\n", ghost_string);
    } else {
        printf("- Ghost Guess: N/A\n");
    }
    printf("- Actual Ghost Type: %s\n", ghost_string);
    printf("\nOverall Result: ");
    
    if (successful_hunters > 0) {
        printf("\033[32mHunters Win!\033[0m\n"); // Green text
    } else {
        printf("\033[31mGhost Wins!\033[0m\n"); // Red text
    }

    house_cleanup(&house);
    return 0;
}