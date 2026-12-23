#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    string gender;
    float score;
};

void input(Student a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "\033[38;2;0;255;0mStudent " << i + 1 << endl;
        
        cout << "\033[38;2;255;255;0mID\033[0m: ";
        cin >> a[i].id;

        cin.ignore();

        cout << "\033[38;2;255;255;0mName\033[0m: ";
        getline(cin, a[i].name);
        
        cout << "\033[38;2;255;255;0mScore\033[0m: ";
        cin >> a[i].score;

        cout << endl;
    }
}

void output(Student a[], int n) {
	cout << " _---------------------------------------------_" << endl;
    cout << left
         << setw(10) << "| ID" 
		 << setw(30) << "| Name" 
		 << setw(10) << "| Score |" << endl
		 << "|_______________________________________________|" << endl;

    for (int i = 0; i < n; i++) {
        cout << left
             << "| " << setw(8) << a[i].id
             << "| " << setw(28) << a[i].name
             //<< fixed << setprecision(2)
             << "| " << setw(5) << a[i].score << " |" << endl;
             	//cout << left << "|   " << setw(15) << setw(12) << ""<< "|" << endl;
			 
				//cout << left << "|   " << setw(15) << setw(12) << "" << "|" << endl;
			 																	   
		cout << "|-----------------------------------------------|" << endl;	 
    } 
	
	cout << " -_____________________________________________-" << endl;
	   
}

void sortStudent(Student a[], int n){
    Student temp;

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (a[i].score < a[j].score) 
            {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }

    cout << "\n\033[38;2;0;255;0m=======Sort Rang Student=======\033[0m\n";
 	
 	/*cout << left
             << setw(10) << "Rang"
             << setw(30) << "Name"
             << setw(10) << "Score" << endl << endl;
 	
    for (int i = 0; i < n; i++)
    {
    	 
        cout << left
			 << setw(10) << i + 1
             << setw(30) << a[i].name
             << fixed << setprecision(2)
             << a[i].score << endl;*/
             
    cout << " _---------------------------------------------_" << endl;
    cout << left
         << setw(10) << "| Rang" 
		 << setw(30) << "| Name" 
		 << setw(10) << "| Score |" << endl
		 << "|_______________________________________________|" << endl;

    for (int i = 0; i < n; i++) {
        cout << left
             << "| " << setw(8) << i + 1
             << "| " << setw(28) << a[i].name      
             << "| " << setw(5) << a[i].score << " |" << endl;
		cout << "|-----------------------------------------------|" << endl;	 
    } 
	
	cout << " -_____________________________________________-" << endl;
	   
}
	         
void searchStudent_id( Student a[] , int n ){
	int idsearch;
	cout << "\033[38;2;255;255;0mInput ID\033[0m : ";
	cin >> idsearch;
	for(int i = 0; i < n; i++ ){
		if( idsearch == a[i].id ){
			cout << "\033[38;2;0;255;0mFound.\033[0m" << endl;
			
			cout << left
         		 << setw(10) << "ID"
         		 << setw(30) << "Name"
         		 << setw(10) << "Score" 
		 		 << endl << endl << endl;	
			
			cout << left
            	 << setw(10) << a[i].id
           		 << setw(30) << a[i].name
           	 	 << fixed << setprecision(2)
            	 << setw(10) << a[i].score << endl;	
			break;
		}	
		
		else 
			cout << "\033[38;2;255;0;0mNO!found.\033[0m" << endl;
	}
	
}

void searchStudent_name( Student a[] , int n ){
	string namesearch;
	cout << "\033[38;2;255;255;0mInput Name\033[0m : ";
	getline(cin , namesearch);
	for(int i = 0; i < n; i++ ){
		if(namesearch == a[i].name){
			cout << "Found." << endl;
		
			cout << left
         		 << setw(10) << "ID"
         		 << setw(30) << "Name"
         		 << setw(10) << "Score" 
		 		 << endl << endl;	
			
			cout << left
            	 << setw(10) << a[i].id
           		 << setw(30) << a[i].name
           	 	 << fixed << setprecision(2)
            	 << setw(10) << a[i].score;	

		}
		else
			cout << "\033[38;2;255;0;0mNO!Found.\033[0m" << endl;
	}
}

int totalStudent( Student a[] , int n ){	
	if(n == 1){
		cout << " _-------------------------------------------_" << endl;
		cout << "| If you want to know, find out for yourself. |" << endl;
		cout << " -___________________________________________-" << endl;
		return 0;
	}
        
    else
    	cout << " _----------------------------_" << endl;
        cout << "|  Total Students = \033[38;2;0;255;0m" << left << setw(11)<< n << "\033[0m|" << endl;
		cout << " -____________________________-" << endl;
}

int main() {
	int s;
    Student x[1000];
    int n;
	
do{	
	// \\033[38;2;255;255;0m color is yellow	
	cout << "\n\033[38;2;0;255;0m======= Menu =======\033[0m" << endl;
	cout << "\033[38;2;255;255;0m1\033[0m. Record Data Student." << endl;
	cout << "\033[38;2;255;255;0m2\033[0m. Lite Data Student." << endl;
	cout << "\033[38;2;255;255;0m3\033[0m. Rang Student." << endl;
	cout << "\033[38;2;255;255;0m4\033[0m. Search Buy ID." << endl;
	cout << "\033[38;2;255;255;0m5\033[0m. Search Buy Name." << endl;
	cout << "\033[38;2;255;255;0m6\033[0m. Total Student." << endl;
	cout << "\033[38;2;255;255;0m7\033[0m. Update Data Student." << endl;
	cout << "\033[38;2;255;255;0m8\033[0m. Delete Data Student." << endl;
	cout << "\033[38;2;255;255;0m0\033[0m. Exit" << endl;
	cout << "\033[38;2;255;255;0mChoose Option\033[0m  : ";
	cin >> s;
	
	switch(s){
		
		case 1:{
			cout << "\n======= \033[38;2;0;255;0mInput Data Student\033[0m  =======\n";
			cout << "\033[38;2;255;255;0mEnter num student\033[0m : ";
    		cin >> n;
            input(x, n);
			break;
		}
		
		case 2:{
			cout << "\n======= \033[38;2;0;255;0mOutput Data Student\033[0m  =======\n";
    		output(x, n);
			break;
		}
		
		case 3:{
			cout << "\n======= \033[38;2;0;255;0mRang Student\033[0m  =======" << endl;
			sortStudent(x , n);
			break;
		}
		
		case 4:{
			cout << "\n======= \033[38;2;0;255;0mSearch Buy ID\033[0m  =======" << endl;
			searchStudent_id( x , n );
			break;
		}
		
		case 5:{
			cout << "\n======= \033[38;2;0;255;0mSearch Buy Name\033[0m  =======" << endl;
			searchStudent_name( x , n );
			break;
		}
		
		case 6:{
			cout << "======= \033[38;2;0;255;0mTotal Student\033[0m  =======" << endl;
			totalStudent( x , n );
			break;
		}
		
		case 7:{
			
			for (int l = 1; l <= 31; l++ ){
				if ( l == 1 )
					cout << " ";
				if ( l == 31 || l == 1 )
					cout << "_";
				else
					cout << "-";		
			}
			cout << endl;
			  
			cout << "|  \033[38;2;0;255;0mSorry, Programming Develops.\033[0m |" << endl;
			
			for (int k = 1; k <= 31; k++ ){
				if ( k == 1 )
					cout << " ";
				if ( k == 31 || k == 1 )
					cout << "-";
				else
					cout << "_";		
			}
			cout << endl;
			break;
		}
		
		case 8:{
			
			for (int l = 1; l <= 31; l++ ){
				if ( l == 1 )
					cout << " ";
				if ( l == 31 || l == 1 )
					cout << "_";
				else
					cout << "-";		
			}
			cout << endl;
			  
			cout << "|  \033[38;2;0;255;0mSorry, Programming Develops.\033[0m |" << endl; // \033[38;2;0;255;0m color is Green
			// \033[0m clear color
			for (int k = 1; k <= 31; k++ ){
				if ( k == 1 )
					cout << " ";
				if ( k == 31 || k == 1 )
					cout << "-";
				else
					cout << "_";		
			}
			cout << endl;
			break;
		}
		
		case 0:{
			cout << " _--------------------_" << endl;
			cout << "|  \033[38;2;255;0;0mProgram is Exited.\033[0m  |"   << endl; // \033[38;2;255;0;0m  color is Red
			cout << " -____________________-" << endl;
			break;
		}
		
	}
 }while( s != 0 );

	
    return 0;
}
