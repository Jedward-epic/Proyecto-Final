


#include <iostream>
#include <iomanip>
#include <string>
#include <bits/stdc++.h>
#include <vector>
#include <fstream>

//ACUERDATE QUE ES MIN HEAP 
using namespace std;

struct Tarea
{
    string task ;
    int prioridad;
    char nota;
    int fecha;
    bool tareaCompletada;

    Tarea() : task(""), prioridad(0), nota('\0'), fecha(0), tareaCompletada(false) {}
    
    Tarea(string _tarea, int _prioridad = 0, char _nota = '\0', int _fecha = 0, bool tarea_Completada = false)
    {
        task = _tarea; 
        prioridad = _prioridad; 
        nota =_nota;
        fecha = _fecha;
        tareaCompletada = tarea_Completada;
    }

    Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha), tareaCompletada(other.tareaCompletada) {}

    Tarea& operator=(const Tarea& other) 
    {
        if (this != &other) 
        {
            task = other.task;
            prioridad = other.prioridad;
            nota = other.nota;
            fecha = other.fecha;
            tareaCompletada = other.tareaCompletada;
        }
        return *this;
    }

    bool operator<(const Tarea& other) const 
    {
        int accum = fecha + prioridad * 10 ;
        int accum_other = other.fecha + other.prioridad * 10;

        if (accum > accum_other)
        {return true;} 

        else
        {return false;}
    }

    bool operator>(const Tarea& other) const 
    {
        int accum = fecha + prioridad * 10 ;
        int accum_other = other.fecha + other.prioridad * 10;

        if (accum < accum_other)
        {return true;}

        else 
        {return false;}
    }

    bool operator==(const Tarea& other) const 
    {
        if(task == other.task)
        {return true;}

        else 
        {return false;}
        
    }
};

template<typename object>
class PriorityQueue 
{
    public:

        // constructor
        PriorityQueue() 
        {
            array.resize(5);
            Conteo = 0;
        }

        // destructor
        ~PriorityQueue() = default;


        PriorityQueue(const PriorityQueue& cpy)
        {
            Conteo = cpy.Conteo;
            array = copy(cpy.array);
            SizeDelArreglo = cpy.SizeDelArreglo;
        }

        // Move Constructor
        PriorityQueue(PriorityQueue&& other)
        {
            Conteo = other.Conteo;
            array = std::move(other.array);
            other.Conteo = 0;
            SizeDelArreglo = other.SizeDelArreglo;
        }

        // Move Assignment Operator
        PriorityQueue& operator=(PriorityQueue&& other)
        {
            if (this != &other)
            {
                SizeDelArreglo = other.SizeDelArreglo;
                Conteo = other.Conteo;
                array = std::move(other.array);
                other.Conteo = 0;
            }
            return *this;
        }

        void insert(const object &x) 
        {

            if( Conteo == SizeDelArreglo - 1) 
            {
                array.resize(array.size() * 2);
                SizeDelArreglo *= 2;
            }

            // Percolate up
            int hole = ++Conteo;
            object copy = x;

            array[0] = std::move(copy);

            for(; x < array[hole / 2]; hole /= 2) 
            {
                array[hole] = std::move(array[hole / 2]);
            }

            array[hole] = std::move(array[0]);
        }


        bool contain(const object &x)
        {
            for(int i = 1; i <= Conteo ; i++)  
            {
                if (array[i] == x)
                {
                    return true;
                }
                
            }

            return false;
        }

        // SOSPECHOSA LA FUNCION NO TENGO IDEA DE QUE VEVOLVER CUANDO NO LO ENCUENTRE
        object find(const object &x)
        {
            if (!contain(x)) // esta idea la saque de maps y sets
            {
                cout << "No existe la tarea, favor insertarla" << endl;
                insert(x);
            }

            for(int i = 1; i <= Conteo; i++)  
            {
                if (array[i] == x)
                {
                    return array[i];
                }
                
            }

        }

        const object& findmin() const
        {
            if (isEmpty())
            {
                cout << "Is empty"<< endl;
            }

            return array[1];
        }

        // Check if empty
        bool isEmpty() const 
        {
            if (Conteo == 0)
            {return true;}
            
            else 
            {return false;}
        }
        
        void deleteElement(const object &x) 
        {
            for (int i = 1; i <= Conteo; ++i) 
            {
                if (array[i] == x) {
                    array[i] = std::move(array[Conteo--]);
                    PercolateDown(i);
                    return;
                }
            }
            cout << "Tarea no encontrada." << endl;
        }

        void deleteMin( )
        {
            if( isEmpty( ) )
            {
                throw runtime_error("No hay mas elementos");
            }

            array[1] = std::move(array[Conteo--]);
            PercolateDown( 1 );
        }
           
        void printQueue() const 
        {
            if (isEmpty()) 
            {
                cout << "La lista de tareas está vacía." << endl;
                return;
            }
            cout << "Tareas pendientes (prioridad alta primero):" << endl;
            PriorityQueue<object> tempQueue = *this; // Copia para no modificar la original
            while (!tempQueue.isEmpty()) 
            {
                const auto& tarea = tempQueue.findMin();
                cout << "- Tarea: " << tarea.task
                        << ", Prioridad: " << tarea.prioridad
                        << ", Fecha: " << tarea.fecha << endl;
                tempQueue.deleteMin();
            }
        }

    


    private :


        int SizeDelArreglo;
        int Conteo;
        vector<object> array;
        
        //Funciones
    
        
        // copy function
        vector<object> copy (const vector<object>& oldarray)
        {
            vector <object> newarray;

            for (int i = 0; i < Conteo ; i++)
            {
                newarray.push_back(oldarray[i]);
            }

            return newarray;
        }

        void PercolateDown(int hole) 
        {
            object tmp = std::move(array[hole]);
            int child;

            for(; hole * 2 <= Conteo; hole = child) 
            {
                child = hole * 2; 

                if (child != Conteo && array[child + 1] < array[child])
                {  
                    ++child;
                }
            
                if (array[child] < tmp)
                {
                    array[hole] = std::move(array[child]);
                }

                else
                {
                    break;
                } 
            } 

            array[hole] = std::move(tmp);
        }

    

};

class CourseManager {
    public:

    void AddClass(const string& name) {
        classes.push_back(name);
    }

    void AddTaskToClass(const string& className, const Tarea& task) {
        for (auto& c: classes) {
            if (c.name == className) {
                c.task.insert(task);
                return;
            }
        }
    }

    void PriorityPerClass() const {
        for (auto &c: classes) {
            cout << "Clase: " << c.name << endl;
            if(c.task.isEmpty() == false) {
                const Tarea &top = c.task.findmin();
                cout << "- Tarea: " << top.task << ", Prioridad: " << top.prioridad << ", Fecha: " << top.fecha << endl;   
            }
            else {
                cout << "No hay tareas. " << endl;
            }
        }
    }

    void ShowGlobalTaskList() const {
        vector<Tarea> allTasks = AllTasks();
        sort(allTasks.begin(), allTasks.end()); 
    
        cout << "Global list of tasks by priority:" << endl;
        for (const auto& t : allTasks) {
            cout << "- " << t.task << " (Prioridad: " << t.prioridad << ", Fecha: " << t.fecha << ")\n";
        }
    }
    
    
    vector<Tarea> AllTasks() const {
        vector<Tarea> allTasks;
        for (const auto& c : classes) {
            PriorityQueue<Tarea> temp = c.task;
            while (!temp.isEmpty()) {
                allTasks.push_back(temp.findmin());
                temp.deleteMin();
            }
        }
        return allTasks;
    }

    void TaskCompleted(const string& name, const string& task) {
        for (auto c: classes) {
            if(c.name == name) {
                PriorityQueue<Tarea> temp;
                bool flag = false;

                while(c.task.isEmpty() == false) {
                    Tarea current = c.task.findmin();
                    c.task.deleteMin();
    
                    if (!flag && current.task == task) {
                        current.tareaCompletada = true;
                        c.completedTask.push_back(current);
                        flag = true;
                    } else {
                        temp.insert(current);
                    }
                }
                
                c.task = move(temp);

                if (!flag) {
                    cout << "Tarea no encontrada en la clase " << name << endl;
                } else {
                    cout << "Tarea '" << task << "' marcada como completada." << endl;
                }

                return;
            }
        }
    cout << "Clase no encontrada: " << name << endl;
    }

    vector<string> GetNames() const {
        vector<string> names;
        for (const auto& c: classes) {
            names.push_back(c.name);
        }

        return names;
    }

    private:
        struct ClassInfo {
            string name;
            PriorityQueue<Tarea> task;
            vector<Tarea> completedTask;

            ClassInfo(const string& class_name) : name(class_name), task() {}
        };

        vector<ClassInfo> classes;
};


int main()
{
    CourseManager cm;
    string clase;
    string task;
    int prioridad;
    char nota;
    int fecha;

    cout << "Cuales son sus clases? ('fin' para finalizar)" << endl;
    while (cin >> clase && clase != "fin") {
        cm.AddClass(clase);
    }

    for (const auto& className: cm.GetNames()) {
        cout << "Añadiendo tareas para la clase: " << className << " ('fin' como tarea para finalizar)" << endl;
        while (true) {
            cout << "Nombre de la tarea: ";
            cin >> task;
            if (task == "fin") break;
    
            cout << "Prioridad: ";
            cin >> prioridad;
    
            cout << "Nota: ";
            cin >> nota;
    
            cout << "Fecha (YYYYMMDD): ";
            cin >> fecha;
    
            Tarea nueva(task, prioridad, nota, fecha);
            cm.AddTaskToClass(className, nueva);
        }
    }
    
    return 0;
}
