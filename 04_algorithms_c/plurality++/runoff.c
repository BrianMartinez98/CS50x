#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// Candidates have name and vote count
typedef struct
{
    string name;
    int votes;
} candidate;

// Array of candidates
candidate candidates[MAX];

// Number of candidates
int candidate_count;

// Function prototypes
bool vote(string name, int rank);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tiedman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    int voter_count = get_int("Number of voters: ");

    // Loop over all voters
    for (int j = 0; j < voter_count; j++)
    {
        int rank = 3;
        for (int i = 0; i < 3; i++)
        {
            string name = get_string("Rank %d: ", i + 1);

            // Check for invalid vote
            if (!vote(name, rank))
            {
                printf("Invalid vote.\n");
                return 3;
            }
            rank--;
        }
        printf("\n");
    }

    // Display winner of election
    print_winner();
    return 0;
}

// Update vote totals given a new vote
bool vote(string name, int rank)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (!strcmp(candidates[i].name, name))
        {
            candidates[i].votes += rank;
            return true;
        }
    }
    return false;
}

// Print the winner (or winners) of the election
void print_winner(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            if (candidates[i].votes < candidates[j].votes)
            {
                string temp = candidates[i].name;
                candidates[i].name = candidates[j].name;
                candidates[j].name = temp;
                int vtemp = candidates[i].votes;
                candidates[i].votes = candidates[j].votes;
                candidates[j].votes = vtemp;
            }
        }
    }
    for (int k = 0; k < candidate_count; k++)
    {
        printf("%s\n", candidates[k].name);
        if (candidates[k].votes > candidates[k + 1].votes)
            break;
    }
    return;
}
