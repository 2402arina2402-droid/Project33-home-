#include <iostream>
using namespace std;

template <typename T>
class Node {
public:
	T value;
	Node* next;

	Node(T value) {
		this->value = value;
		next = nullptr;
	}
};

template <typename T>
class List {
private:
	Node<T>* head;
	Node<T>* tail;
public:

	List() {
		head = nullptr;
		tail = nullptr;
	}

	void AddToHead(T value) {
		Node<T>* temp = new Node<T>(value);
		if (head == nullptr) {
			head = temp;
			tail = temp;
		}
		else {
			temp->next = head;
			head = temp;
		}
	}

	void AddToTail(T value) {
		Node<T>* temp = new Node<T>(value);
		if (tail == nullptr) {
			head = temp;
			tail = temp;
		}
		else {
			tail->next = temp;
			tail = temp;
		}
	}

	void DeleteFromHead() {
		if (head == nullptr) {
			return;
		}
		Node<T>* temp = head;
		head = head->next;
		delete temp;

		if (head == nullptr) {
			tail = nullptr;
		}
	}

	void DeleteFromTail() {
		if (head == nullptr) {
			return;
		}
		if (head == tail) {
			delete head;
			head == nullptr;
			tail == nullptr;
			return;
		}

		Node<T>* current = head;
		while (current->next != tail) {
			current = current->next;
		}
		delete tail;
		tail = current;
		tail->next = nullptr;
	}

	void DeleteAll() {
		while (head != nullptr) {
			DeleteFromHead();
		}
	}

	void Show() {
		Node<T>* current = head;
		while (current != nullptr) {
			cout << current->value << " ";
			current = current->next;
		}
		cout << endl;
	}

	void InsertAt(int pos, T value) {
		if (pos == 0) {
			AddToHead(value);
			return;
		}
		Node<T>* current = head;
		for (int i = 0; i < pos - 1 && current != nullptr; i++) {
			current = current->next;
		}
		if (current == nullptr) {
			return;
		}
		Node<T>* temp = new Node<T>(value);
		temp->next = current->next;
		current->next = temp;

		if (temp->next == nullptr) {
			tail = temp;
		}
	}

	void DeleteAt(int pos) {
		if (head == nullptr) {
			return;
		}
		if (pos == 0) {
			DeleteFromHead();
			return;
		}
		Node<T>* current = head;
		for (int i = 0; i < pos - 1 && current->next != nullptr; i++) {
			current = current->next;
		}
		if (current->next == nullptr) {
			return;
		}
		Node<T>* temp = current->next;
		current->next = temp->next;
		if (temp == tail) {
			tail = current;
		}
		delete temp;
	}

	int Find(T value) {
		Node<T>* current = head;
		int index = 0;
		while (current != nullptr) {
			if (current->value == value) {
				return index;
			}
			current = current->next;
			index++;
		}
		return -1;
	}

	int Replace(int newValue, int oldValue) {
		Node<T>* current = head;
		int count = 0;
		while (current != nullptr) {
			if (current->value == oldValue) {
				current->value = newValue;
				count++;
			}
			current = current->next;
		}
		if (count == 0) {
			return -1;
		}
		return count;
	}

	void Reverse() {
		Node<T>* prev = nullptr;
		Node<T>* current = head;
		Node<T>* next = nullptr;
		tail = head;
		while (current != nullptr) {
			next = current->next;
			current->next = prev;
			prev = current;
			current = next;
		}
		head = prev;
	}

	Node<T>* Clone() {
		if (head == nullptr) {
			return nullptr;
		}
		Node<T>* newHead = new Node<T>(head->value);
		Node<T>* currentOld = head->next;
		Node<T>* currentNew = newHead;
		while (currentOld != nullptr) {
			currentNew->next = new Node<T>(currentOld->value);
			currentNew = currentNew->next;
			currentOld = currentOld->next;
		}
		return newHead;
	}

	List<T> operator+(List<T>& other) {
		List<T> result;
		Node<T>* current = head;
		while (current != nullptr) {
			result.AddToTail(current->value);
			current = current->next;
		}
		current = other.head;

		while (current != nullptr) {
			result.AddToTail(current->value);
			current = current->next;
		}
		return result;
	}

	List<T> operator*(List<T>& other) {
		List<T> result;
		Node<T>* current1 = head;
		while (current1 != nullptr) {
			Node<T>* current2 = other.head;
			while (current2 != nullptr) {
				if (current1->value == current2.value) {
					result.AddToTail(current1->value);
					break;
				}
				current1 = current1->next;
			}
			current2 = current2->next;
		}
		return result;
	}
};

template <typename T>
class Stack {
private:
	Node<T>* head;
public:
	Stack() {
		head = nullptr;
	}
	
	bool IsEmpty() {
		return head == nullptr;
	}

	void Push(T value) {
		Node<T>* temp = new Node<T>(value);
		temp->next = head;
		head = temp;
	}

	void Pop() {
		if (IsEmpty()) {
			return;
		}
		Node<T>* temp = head;
		head = head->next;
		delete temp;
	}

	T Top() {
		if (IsEmpty()) {
			cout << "Stack is empty!" << endl;
			return T();
		}
		return head->value;
	}

	void Show() {
		Node<T>* current = head;
		while (current != nullptr) {
			cout << current->value << " ";
			current = current->next;
		}
		cout << endl;
	}

	~Stack() {
		while (!IsEmpty()) {
			Pop();
		}
	}
};


int main() {
	List<int> list;

	list.AddToHead(1);
	list.AddToHead(2);
	list.AddToHead(3);
	cout << "List after add: ";
	list.Show();

	list.AddToTail(4);
	list.AddToTail(5);
	cout << "List after add: ";
	list.Show();

	list.DeleteFromHead();
	cout << "List after delete from head: ";
	list.Show();

	list.DeleteFromTail();
	cout << "List after delete from tail: ";
	list.Show();

	list.DeleteAll();
	cout << "List after delete all: ";
	list.Show();

	list.AddToTail(1);
	list.AddToTail(2);
	list.AddToTail(3);
	list.AddToTail(7);

	cout << "List rebuilt: ";
	list.Show();

	list.InsertAt(2, 7);
	cout << "After insert: ";
	list.Show();

	list.DeleteAt(2);
	cout << "After delete at pos: ";
	list.Show();

	cout << "Find 7: " << list.Find(7) << endl;

	cout << "Replace 7 with 8: " << list.Replace(8, 7) << endl;
	cout << "After replace: ";
	list.Show();

	list.Reverse();
	cout << "After reverse: ";
	list.Show();

	Node<int>* clonedHead = list.Clone();
	cout << "Cloned list: ";
	Node<int>* temp = clonedHead;
	while (temp != nullptr) {
		cout << temp->value << " ";
		temp = temp->next;
	}
	cout << endl;

	List<int> list2;
	list2.AddToTail(10);
	list2.AddToTail(20);
	list2.AddToTail(8);

	cout << "Second list: ";
	list2.Show();

	List<int> sum = list + list2;
	cout << "List + List2: ";
	sum.Show();

	List<int> inter = list * list2;
	cout << "Common elements (list * list2): ";
	inter.Show();

}