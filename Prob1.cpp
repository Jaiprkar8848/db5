#include<bits/stdc++.h>
#include<pthread.h>
using namespace std;

#ifndef N
#define N 10000
#endif

#ifndef M
#define M 2
#endif
vector<int> A(N);
class ListNode
{
    public:
    int val;
    ListNode* next;
    ListNode(int x): val(x), next(NULL) {}
};
ListNode* head = NULL;
pthread_mutex_t lock1;
long long idx = 0;
bool verifier(vector<int>&A, ListNode* head)
{
    ListNode* temp= head;
    int i=0;
    while(i<N && temp!=NULL)
        {
            if(A[i] == temp->val)
            {
                i++;
                temp = temp->next;
            }
            else
            {
                return false;
            }    
        }
    if(i==N && temp==NULL)
        return true;
    return false;
}    
void* insert(void* index)
{
    head = new ListNode(A[0]);
    ListNode* current = head;

    pthread_mutex_lock(&lock1);
    // Critical Section
    for(int i=1; i<N; i++)
    {
        ListNode* newNode = new ListNode(A[i]);
        current->next = newNode;
        current = newNode;
    }
    
    pthread_mutex_unlock(&lock1);
    return NULL;
}
int main()
{
pthread_mutex_init(&lock1, NULL);
for(int i=0; i<N; i++)
{
    cin >> A[i];
}
vector<pthread_t> Thread(M);
for(int i=0; i<M; i++)
{
    pthread_create(&Thread[i], NULL, insert, NULL);
    pthread_join(Thread[i], NULL);
}
if(verifier(A, head))
        cout << "Linked List matches the sequence in the vector" << endl;
    else
        cout << "Linked List doesn't matches the sequence in the vector" << endl;
{
    while(head!=NULL)
{
    cout << head->val << " ";
    head = head->next;
}cout<<endl;
}
return 0;
}