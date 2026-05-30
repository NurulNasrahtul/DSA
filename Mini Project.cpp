#include <iostream>
#include <fstream>
#include <string>

using namespace std;

/* =========================
   CONSTANT
   ========================= */
const int MAX = 100;

/* =========================
   STUDENT STRUCT
   ========================= */
struct Student {
    string id;
    string name;
    float cgpa;
};

/* =========================
   MERGE SORT (ARRAY VERSION)
   ========================= */
void mergeCGPA(Student arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Student L[MAX], R[MAX];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].cgpa < R[j].cgpa || L[i].cgpa == R[j].cgpa) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSortCGPA(Student arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortCGPA(arr, left, mid);
        mergeSortCGPA(arr, mid + 1, right);
        mergeCGPA(arr, left, mid, right);
    }
}

void mergeID(Student arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Student L[MAX], R[MAX];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].id < R[j].id || L[i].id == R[j].id) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSortID(Student arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortID(arr, left, mid);
        mergeSortID(arr, mid + 1, right);
        mergeID(arr, left, mid, right);
    }
}

/* =========================
   BINARY SEARCH (BY ID)
   ========================= */
int binarySearch(Student arr[], int n, string targetID) {
    int low = 0, high = n - 1;

    mergeSortID(arr, 0, n - 1);
    mergeID(arr, 0, (n - 1) / 2, n - 1);

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid].id == targetID)
            return mid;
        else if (arr[mid].id < targetID)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

/* =========================
   BINARY SEARCH TREE
   ========================= */
struct BSTNode {
    Student data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* createNode(Student s) {
    BSTNode* node = new BSTNode;
    node->data = s;
    node->left = node->right = NULL;
    return node;
}

BSTNode* insertBST(BSTNode* root, Student s) {
    if (root == NULL)
        return createNode(s);

    if (s.id < root->data.id)
        root->left = insertBST(root->left, s);
    else
        root->right = insertBST(root->right, s);

    return root;
}

void inorder(BSTNode* root, ofstream& fout) {
    if (root != NULL) {
        inorder(root->left, fout);
        cout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
        fout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
        inorder(root->right, fout);
    }
}

void preorder(BSTNode* root, ofstream& fout) {
    if (root != NULL) {
        cout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
        fout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
        preorder(root->left, fout);
        preorder(root->right, fout);
    }
}

void postorder(BSTNode* root, ofstream& fout) {
    if (root != NULL) {
        postorder(root->left, fout);
        postorder(root->right, fout);
        cout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
        fout << root->data.id << " "
             << root->data.name << " "
             << root->data.cgpa << endl;
    }
}

/* =========================
   MAIN PROGRAM
   ========================= */
int main() {
    ifstream fin("students.txt");
    ofstream fout("output.txt");

    if (!fin) {
        cout << "Error: students.txt not found." << endl;
        return 1;
    }

    Student students[MAX];
    int count = 0;

    while (fin >> students[count].id
               >> students[count].name
               >> students[count].cgpa) {
        count++;
    }
    fin.close();

    /* SORT */
    mergeSortID(students, 0, count - 1);

    cout << "\n=== Sorted By ID ===\n";
    fout << "=== Sorted By ID ===\n";
    
    for (int i = 0; i < count; i++) {
            cout << students[i].id << " "
                << students[i].name << " "
                << students[i].cgpa << endl;

            fout << students[i].id << " "
                << students[i].name << " "
                << students[i].cgpa << endl;
        }

    mergeSortCGPA(students, 0, count - 1);

    cout << "\n=== Sorted By CGPA ===\n";
    fout << "=== Sorted By CGPA ===\n";
    
    for (int i = 0; i < count; i++) {
            cout << students[i].id << " "
                << students[i].name << " "
                << students[i].cgpa << endl;

            fout << students[i].id << " "
                << students[i].name << " "
                << students[i].cgpa << endl;
        }

    /* SEARCH */
    string searchID;
    cout << "\nEnter Student ID to search: ";
    cin >> searchID;

    int index = binarySearch(students, count, searchID);

    if (index != -1) {
        cout << "Record Found: "
             << students[index].id << " "
             << students[index].name << " "
             << students[index].cgpa << endl;

        fout << "\nRecord Found: "
             << students[index].id << " "
             << students[index].name << " "
             << students[index].cgpa << endl;
    } else {
        cout << "Record not found" << endl;
        fout << "\nRecord not found" << endl;
    }

    /* BST */
    BSTNode* root = NULL;
    for (int i = 0; i < count; i++)
        root = insertBST(root, students[i]);

    cout << "\n--- Inorder Traversal ---\n";
    fout << "\n--- Inorder Traversal ---\n";
    inorder(root, fout);

    cout << "\n--- Preorder Traversal ---\n";
    fout << "\n--- Preorder Traversal ---\n";
    preorder(root, fout);

    cout << "\n--- Postorder Traversal ---\n";
    fout << "\n--- Postorder Traversal ---\n";
    postorder(root, fout);

    fout.close();
    system("pause");
    return 0;
}