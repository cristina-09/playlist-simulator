#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>


// PROJECT: MUSIC PLAYLIST SIMULATOR (circular linked list)

typedef struct lnode{
     int index;                         // song id
     char title[60];
     char artist[60];
     int duration_sec;
     struct lnode *next;
}lnode;

lnode *first, *last;                    // global pointers
lnode *current;                         // pointer to the current song (for next/play)

void incnode(lnode *mynode);
int id_exists(int id);
void init_list();
void add_node();
void add_node_top();
void delete_node_top();
void delete_node_bot();
void add_middle(int user_index);
void delete_node_middle(int user_index);
void readthelist();

void make_circular();
void play_current();
void next_song();
void repeat_playlist();
void clear_list();

void init_list(){
    first=last=NULL;
    current=NULL;
}


void make_circular(){                        // circular list: last->next = first
    if(first==NULL || last==NULL) {
        return;                              // check to prevent a segmentation fault
    }
    last->next = first;
}

void add_node(){                        // adds a node at the end
    lnode *mynode;
    mynode=(lnode*)malloc(sizeof(lnode));
    if(mynode==NULL){
        printf("Error\n");   // prevents dereferencing NULL (segmentation fault)
        return;
    }

    incnode(mynode);

    if(first == NULL && last==NULL){
        first = mynode;
        last = mynode;
        mynode -> next = NULL;          // temporary, until the last node is linked back to the first
        current = first;                // the current song is set at the first insertion
    }
    else{
        last -> next = mynode;
        last = mynode;
        mynode -> next = NULL;
    }

    make_circular();
}

void add_node_top(){
    lnode *mynode;
    mynode=(lnode*)malloc(sizeof(lnode));
    if(mynode==NULL){
        printf("Error\n");
        return;
    }

    incnode(mynode);

    if(first==NULL){
        first = last = mynode;          // the list is created if it does not exist
        mynode->next = NULL;
        current = first;
    }
    else{
        mynode -> next = first;
        first = mynode;
    }

    make_circular();
}

void delete_node_top(){
    if(first==NULL){
        printf("The playlist is empty.\n");
        return;
    }

    if(first==last){
        free(first);
        first=last=NULL;
        current=NULL;
        return;
    }

    lnode *temp=first;


    first = temp -> next;
    if(current==temp) {
        current=first;                  // in case the current song is deleted
    }
    last->next = first;                 // keeps the list circular
    free(temp);
}

void delete_node_bot(){
    if(first==NULL){
        printf("The playlist is empty.\n");
        return;
    }

    if(first==last){
        free(first);
        first=last=NULL;
        current=NULL;
        return;
    }

    lnode *temp=first;

    while(temp->next!=last){   // stops at the second to last node
         temp=temp->next;
    }

    if(current==last){
       current=first;
    }                          // if the current song is the last one, the first song becomes current

    free(last);
    last=temp;
    last->next=first;          // keeps the list circular
}

void add_middle(int user_index){
    lnode *temp=first;
    if(temp==NULL){
        printf("You need at least one song in the playlist.\n");
        return;
    }

    // since the list is circular, we stop when we get back to first
    while(temp->index!=user_index && temp->next!=first){
        temp=temp->next;
    }

    if(temp->index!=user_index){
        printf("ID %d does not exist in the playlist.\n", user_index);
        return;
    }

    // the checks are done first, so the user does not enter the song data for nothing
    lnode *mynode;
    mynode=(lnode*)malloc(sizeof(lnode));
    if(mynode==NULL){
        printf("Error\n");
        return;
    }

    incnode(mynode);

    mynode->next=temp->next;
    temp->next=mynode;

    if(temp==last){
       last=mynode;
    }                     // if the song was added after the last node
    make_circular();

    printf("The song has been added after ID %d.\n", temp->index);
}

void delete_node_middle(int user_index){
    if(first==NULL){
        printf("The playlist is empty.\n");
        return;
    }


    if(first->index==user_index){
        delete_node_top();
        printf("The song with ID %d has been deleted.\n", user_index);
        return;
    }

    lnode *temp1=first;
    lnode *temp2=NULL;

    // find the node before the one with the requested id
    while(temp1->next!=first && (temp1->next)->index!=user_index){
        temp1=temp1->next;
    }

    if(temp1->next==first){
        printf("ID %d does not exist in the playlist.\n", user_index);
        return;
    }

    temp2=temp1 -> next;      // temp2 is the node to delete

    if(temp2==last){
        delete_node_bot();
        printf("The song with ID %d has been deleted.\n", user_index);
        return;
    }

    if(current==temp2){
        current=temp2->next; // in case the current song is deleted
    }

    temp1->next = temp2->next;
    free(temp2);

    make_circular();
    printf("The song with ID %d has been deleted.\n", user_index);
}

// checks if an id already exists in the playlist
int id_exists(int id){
    if(first==NULL){
        return 0;
    }

    lnode *temp=first;
    do{
        if(temp->index==id){
            return 1;
        }
        temp=temp->next;
    }while(temp!=first);

    return 0;
}

void incnode(lnode *node){
    printf("Enter song ID: ");
    scanf("%d", &node->index);

    while(id_exists(node->index)){    // the id must be unique
        printf("ID %d already exists. Choose another ID: ", node->index);
        scanf("%d", &node->index);
    }

    printf("Enter title: ");
    scanf(" %59[^\n]", node->title);

    printf("Enter artist: ");
    scanf(" %59[^\n]", node->artist);

    printf("Enter duration (sec): ");
    scanf("%d", &node->duration_sec);
}
// Goes through the playlist
void readthelist(){
   if (first==NULL){
       printf("The playlist is empty.\n");
       return;
   }

   lnode *temp=first;
   int i=1;
   do{
       printf("Song %d: id=%d | %s - %s | %d sec\n", i, temp->index, temp->artist, temp->title, temp->duration_sec);
       temp=temp->next;
       i++;
   }while(temp!=first);

   if(current!=NULL){
       printf("Current song: id=%d | %s - %s\n", current->index, current->artist, current->title);
   }
}

// Shows the current song
void play_current(){
    if(current==NULL){
        printf("No current song (the playlist is empty).\n");
        return;
    }
    printf("PLAY: id=%d | %s - %s | %d sec\n", current->index, current->artist, current->title, current->duration_sec);
}

// Moves to the next song
void next_song(){
    if(current==NULL){
        printf("The playlist is empty.\n");
        return;
    }
    current=current->next;
    play_current();
}

// Goes through the whole playlist once and shows the songs (repeat)
void repeat_playlist(){
    if(first==NULL){
        printf("The playlist is empty.\n");
        return;
    }

    lnode *temp=first;
    printf("Replay (one full loop):\n");

    do{
        printf("-> %s - %s (%d sec)\n", temp->artist, temp->title, temp->duration_sec);
        temp=temp->next;
    }while(temp!=first);
}

// Frees the memory
void clear_list(){
    if(first==NULL){
       return;
    }

    // the circle is broken temporarily, so the nodes can be deleted one by one
    last->next=NULL;

    lnode *temp=first;
    while(temp!=NULL){
        lnode *x=temp;
        temp=temp->next;
        free(x);
    }

    first=last=current=NULL;
}

int main(){
    int opt;
    int idx;

    init_list();

    while(1){
        printf("\n===== PLAYLIST MENU =====\n");
        printf("1. Add song at the end\n");
        printf("2. Add song at the beginning\n");
        printf("3. Add song after an ID\n");
        printf("4. Delete the first song\n");
        printf("5. Delete the last song\n");
        printf("6. Delete song by ID\n");
        printf("7. Show playlist\n");
        printf("8. Play current song\n");
        printf("9. Next song\n");
        printf("10. Repeat playlist\n");
        printf("0. Exit\n");
        printf("Choose: ");

        if(scanf("%d",&opt) != 1){
            printf("Invalid input.\n");
            break;
        }

        if(opt==1){
            add_node();
        }
        else if(opt==2){
            add_node_top();
        }
        else if(opt==3){
            printf("After which ID?: ");
            scanf("%d",&idx);
            add_middle(idx);
        }
        else if(opt==4){
            delete_node_top();
        }
        else if(opt==5){
            delete_node_bot();
        }
        else if(opt==6){
            printf("ID of the song to delete: ");
            scanf("%d",&idx);
            delete_node_middle(idx);
        }
        else if(opt==7){
            readthelist();
        }
        else if(opt==8){
            play_current();
        }
        else if(opt==9){
            next_song();
        }
        else if(opt==10){
            repeat_playlist();
        }
        else if(opt==0){
            clear_list();
            printf("Bye!\n");
            return 0;
        }
        else{
            printf("Invalid option.\n");
        }
    }

    clear_list();
    return 0;
}
