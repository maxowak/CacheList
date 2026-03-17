#include <iostream>
#define MAX_ITERATORS 10

using namespace std;
struct block
{
    block *next;
    block *prev;
    unsigned long long int *array;
    int count;
};

struct iter
{
    block *iterator_block;
    int position_in_block;
};

void initialize_list (int size, block* &beg, block* &end, int &block_elements)
{
    block_elements=(size-sizeof(block))/sizeof(unsigned long long int);
    block *newblock = new block;
    newblock->next=NULL;
    newblock->prev=NULL;
    newblock->count=0;
    newblock->array = new unsigned long long int[block_elements];
    beg=newblock;
    end=newblock;
}

void initialize_iterator (char iter_value, int iter_number, iter* iters, block* &beg, block* &end)
{
    if (iter_value=='B')
    {
        iters[iter_number].iterator_block=beg;
        iters[iter_number].position_in_block=0;
    }
    else if (iter_value=='E')
    {
        iters[iter_number].iterator_block=end;
        iters[iter_number].position_in_block=(end->count)-1;
    }
    else
    {
        int value;
        value=(int)(iter_value-'0');
        iters[iter_number].iterator_block=iters[value].iterator_block;
        iters[iter_number].position_in_block=iters[value].position_in_block;
    }
}

void move_iterator_up (iter* iters, int iter_number)
{
    if (iters[iter_number].position_in_block==(iters[iter_number].iterator_block->count)-1)
    {
        if (iters[iter_number].iterator_block->next!=NULL)
        {
            iters[iter_number].iterator_block=iters[iter_number].iterator_block->next;
            iters[iter_number].position_in_block=0;
        }
    }
    else
    {
        iters[iter_number].position_in_block++;
    }
}

void move_iterator_down (iter* iters, int iter_number)
{
    if (iters[iter_number].position_in_block==0)
    {
        if (iters[iter_number].iterator_block->prev!=NULL)
        {
            iters[iter_number].iterator_block=iters[iter_number].iterator_block->prev;
            iters[iter_number].position_in_block=(iters[iter_number].iterator_block->count)-1;
        }
    }
    else
    {
        iters[iter_number].position_in_block--;
    }
}

void split_block(block* &current, int block_elements, iter* iters, block* &end)
{
    block *newblock = new block;
    newblock->next=current->next;
    newblock->prev=current;
    newblock->count=0;
    newblock->array = new unsigned long long int[block_elements];
    current->next=newblock;
    for (int i=0; i<(block_elements/2); i++)
    {
        newblock->array[i]=current->array[i+(block_elements/2)];
        newblock->count++;
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current && iters[i].position_in_block>=(current->count)/2)
        {
            iters[i].iterator_block=newblock;
            iters[i].position_in_block-=(current->count)/2;
        }
    }
    current->count/=2;
    if (newblock->next==NULL)
    {
        end=newblock;
    }
    else
    {
        newblock->next->prev=newblock;
    }
}

block* find_current_block_in_iterators(char iterator, iter* iters, block* beg, block* end)
{
    if (iterator=='B') return beg;
    else if (iterator=='E') return end;
    else
    {
        int iter_number=(int)(iterator-'0');
        return iters[iter_number].iterator_block;
    }
}

int find_position_in_iterators (char iterator, iter* iters, block* end, bool list_empty)
{
    if (iterator=='B') return 0;
    else if (iterator=='E')
    {
        if (list_empty)
        {
            return 0;
        }
        else
        {
            return end->count-1;
        }
    }
    else
    {
        int iter_number=(int)(iterator-'0');
        return iters[iter_number].position_in_block;
    }
}

void add_element_before_iterator (char add, block* &beg, block* &end, iter* iters, unsigned long long int value, bool &list_empty, int block_elements)
{
    block *current;
    int position;
    current=find_current_block_in_iterators(add ,iters,beg,end);
    position=find_position_in_iterators(add,iters,end,list_empty);
    if (current->count==block_elements)
    {
        split_block(current,block_elements,iters,end);
    }
    current=find_current_block_in_iterators(add ,iters,beg,end);
    position=find_position_in_iterators(add,iters,end,list_empty);
    for (int i=block_elements-1; i>position; i--)
    {
        current->array[i]=current->array[i-1];
    }
    current->array[position]=value;
    current->count++;
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current && iters[i].position_in_block>=position)
        {
            iters[i].position_in_block++;
            if (list_empty)
            {
                iters[i].position_in_block--;
            }
        }
    }
    if (list_empty)
    {
        list_empty=false;
    }
}

void add_element_after_iterator (char add, block* &beg, block* &end, iter* iters, unsigned long long int value, bool &list_empty, int block_elements)
{
    block *current;
    int position;
    current=find_current_block_in_iterators(add ,iters,beg,end);
    position=find_position_in_iterators(add,iters,end,list_empty);
    if (current->count==block_elements)
    {
        split_block(current,block_elements,iters,end);
    }
    current=find_current_block_in_iterators(add ,iters,beg,end);
    position=find_position_in_iterators(add,iters,end,list_empty);
    if (list_empty)
    {
        position=-1;
    }
    for (int i=block_elements-1; i>position+1; i--)
    {
        current->array[i]=current->array[i-1];
    }
    current->array[position+1]=value;
    current->count++;
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current && iters[i].position_in_block>position)
        {
            iters[i].position_in_block++;
            if (list_empty)
            {
                iters[i].position_in_block--;
            }
        }
    }
    if (list_empty)
    {
        list_empty=false;
    }
}

void borrow_one_element_from_next_block (block* current, iter* iters)
{
    current->array[current->count]=current->next->array[0];
    current->count++;
    current->next->count--;
    for (int i=0; i<current->next->count; i++)
    {
        current->next->array[i]=current->next->array[i+1];
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current->next)
        {
            if (iters[i].position_in_block==0)
            {
                iters[i].iterator_block=current;
                iters[i].position_in_block=current->count-1;
            }
            else
            {
                iters[i].position_in_block--;
            }
        }
    }
}

void merge_with_next_block(block* current, iter* iters, block* &end)
{
    for (int i=0; i<(current->next->count); i++)
    {
        current->array[current->count+i]=current->next->array[i];
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current->next)
        {
            iters[i].iterator_block=current;
            iters[i].position_in_block+=current->count;
        }
    }
    block *to_delete=current->next;
    current->next=to_delete->next;
    if (current->next==NULL)
    {
        end=current;
    }
    else
    {
        current->next->prev=current;
    }
    current->count+=to_delete->count;
    delete to_delete;
}

void borrow_one_element_from_prev_block (block* current, iter* iters, int &position)
{
    for (int i=current->count; i>0; i--)
    {
        current->array[i]=current->array[i-1];
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current)
        {
            iters[i].position_in_block++;
        }
        if (iters[i].iterator_block==current->prev && iters[i].position_in_block==current->prev->count-1)
        {
            iters[i].iterator_block=current;
            iters[i].position_in_block=0;
        }
    }
    current->array[0]=current->prev->array[current->prev->count-1];
    current->count++;
    current->prev->count--;
    position++;
}

void merge_with_prev_block (block* current, iter* iters,int &position, block* &beg)
{
    for (int i=0; i<current->count; i++)
    {
        current->array[current->prev->count+i]=current->array[i];
    }
    for (int i=0; i<current->prev->count; i++)
    {
        current->array[i]=current->prev->array[i];
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current)
        {
            iters[i].position_in_block+=current->prev->count;
        }
        if (iters[i].iterator_block==current->prev)
        {
            iters[i].iterator_block=current;
        }
    }
    position+=current->prev->count;
    block *to_delete=current->prev;
    current->prev=to_delete->prev;
    if (current->prev==NULL)
    {
        beg=current;
    }
    else
    {
        current->prev->next=current;
    }
    current->count+=to_delete->count;
    delete to_delete;
}

void remove_element_at_iterator (char rem, block* &beg, block* &end, iter* iters, int block_elements, bool &list_empty)
{
    block *current;
    int position;
    current=find_current_block_in_iterators(rem,iters,beg,end);
    position=find_position_in_iterators(rem,iters,end,list_empty);
    if ((current->count)-1<=block_elements/3)
    {
        if (current->next!=NULL)
        {
            if ((current->next->count)-1<=block_elements/3)
            {
                merge_with_next_block(current,iters,end);
            }
            else
            {
                borrow_one_element_from_next_block(current,iters);
            }
        }
        else if (current->prev!=NULL)
        {
            if (current->prev->count-1<=block_elements/3)
            {
                merge_with_prev_block(current,iters,position,beg);
            }
            else
            {
                borrow_one_element_from_prev_block(current,iters,position);
            }
        }
    }
    for (int i=position; i<current->count; i++)
    {
        current->array[i]=current->array[i+1];
    }
    for (int i=0; i<MAX_ITERATORS; i++)
    {
        if (iters[i].iterator_block==current && iters[i].position_in_block>position)
        {
            iters[i].position_in_block--;
        }
        if (iters[i].iterator_block==current && iters[i].position_in_block==position && position==current->count-1)
        {
            if (current->next!=NULL)
            {
                iters[i].iterator_block=current->next;
                iters[i].position_in_block=0;
            }
            else
            {
                iters[i].position_in_block--;
            }
        }
    }
    current->count--;
    if (current->count==0)
    {
        list_empty=true;
    }
}

void print (char p, block* beg, iter* iters)
{
    if (p=='A')
    {
        block *current=beg;
        while(current->next!=NULL)
        {
            for (int i=0; i<(current->count); i++)
            {
                cout<<current->array[i]<<" ";
            }
            current=current->next;
        }
        for (int i=0; i<(current->count); i++)
        {
            cout<<current->array[i]<<" ";
        }
        cout<<endl;
    }
    else
    {
        int iter_number=(int)(p-'0');
        cout<<iters[iter_number].iterator_block->array[iters[iter_number].position_in_block]<<endl;
    }
}

void delete_list(block* beg)
{
    block *current=beg;
    while (current->next!=NULL)
    {
        block *to_delete=current;
        current=current->next;
        delete to_delete;
    }
    delete current;
}

int main()
{
    int size, block_elements;
    bool list_empty=true;
    block *beg, *end;
    iter iters[10];
    char command[100];
    while (cin>>command)
    {
        if (command[0]=='I')
        {
            cin>>size;
            initialize_list(size, beg, end, block_elements);
        }
        if (command[0]=='i')
        {
            int iter_number;
            int help;
            char iter_value[3];
            cin>>iter_number;
            help=iter_number;
            cin>>iter_value;
            iter_number=help;
            initialize_iterator(iter_value[0], iter_number,iters,beg,end);
        }
        if (command[0]=='+')
        {
            int iter_number;
            cin>>iter_number;
            move_iterator_up(iters,iter_number);
        }
        if (command[0]=='-')
        {
            int iter_number;
            cin>>iter_number;
            move_iterator_down(iters,iter_number);
        }
        if (command[0]=='.')
        {
            char add[3];
            unsigned long long int value;
            cin>>add>>value;
            add_element_before_iterator(add[0],beg,end,iters,value,list_empty,block_elements);
        }
        if (command[0]=='A')
        {
            char add[3];
            unsigned long long int value;
            cin>>add>>value;
            add_element_after_iterator(add[0],beg,end,iters,value,list_empty,block_elements);
        }
        if (command[0]=='R')
        {
            char rem[3];
            cin>>rem;
            remove_element_at_iterator(rem[0],beg,end,iters,block_elements,list_empty);
        }
        if (command[0]=='P')
        {
            char p[3];
            cin>>p;
            print (p[0],beg,iters);
        }
    }
    delete_list(beg);
    return 0;
}
