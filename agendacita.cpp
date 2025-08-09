#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <conio.h>
using namespace std;

// TDA para cita
struct cita
{
    string cedPaciente;
    string nombrePaciente;
    string apellidoPaciente;
    string fecha;
    string hora;
    string especialidad;
    string nombreMedico;
    string estadoCita;
};

//funcion para validar cedula 
bool ValidarCedula(const string &cedula)
{
    if (cedula.length() != 10)
    {
        cerr << "La cedula debe tener 10 digitos." << endl;
        return false;
    }
    // Validar que los primeros dos digitos sean numeros
    for (int i = 0; i < 2; ++i)
    {
        if (!isdigit(cedula[i]))
        {
            cerr << "Los primeros dos digitos deben ser numeros." << endl;
            return false;
        }
    }
    // Validar que el resto de la cedula sea numerico
    for (size_t i = 2; i < cedula.length(); ++i)
    {
        if (!isdigit(cedula[i]))
        {
            cerr << "La cedula debe contener solo numeros." << endl;
            return false;
        }
    }
    return true;
}



//funcion para agregar una nueva cita
void RegistrarCita(cita nuevaCita)
{
    ofstream archivo("citas.txt", ios::app);
    if (archivo.is_open())
    {
        archivo << nuevaCita.cedPaciente << "|"
                << nuevaCita.nombrePaciente << "|"
                << nuevaCita.apellidoPaciente << "|"
                << nuevaCita.fecha << "|"
                << nuevaCita.hora << "|"
                << nuevaCita.especialidad << "|"
                << nuevaCita.nombreMedico << "|"
                << nuevaCita.estadoCita << "\n";
        archivo.close();
        cout << "Cita registrada exitosamente." << endl;
    }
    else
    {
        cerr << "Error al abrir el archivo." << endl;
    }
}

bool ValidarDatos(const cita &nuevaCita)
{
    if (nuevaCita.cedPaciente.empty() || nuevaCita.nombrePaciente.empty() ||
        nuevaCita.apellidoPaciente.empty() || nuevaCita.fecha.empty() ||
        nuevaCita.hora.empty() || nuevaCita.especialidad.empty() ||
        nuevaCita.nombreMedico.empty() || nuevaCita.estadoCita.empty())
    {
        cerr << "Todos los campos son obligatorios." << endl;
        return false;
    }
    return true;
}

bool EsBisiesto(int anio){
    if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
        return true;
    return false;
}

bool FechaValida(const string &fecha)
{
    // Verificar el formato DD-MM-YYYY
    if (fecha.length() != 10 || fecha[2] != '-' || fecha[5] != '-')
        return false;

    // Extraer día, mes y año
    int dia = stoi(fecha.substr(0, 2));
    int mes = stoi(fecha.substr(3, 2));
    int anio = stoi(fecha.substr(6, 4));

    //validar rango del año
    if (anio < 2025)
        return false;

    // Validar rango de mes
    if (mes < 1 || mes > 12)
        return false;

    // Validar días del mes
    int diasEnMes = 31;
    if (mes == 2)
    {
        diasEnMes = EsBisiesto(anio) ? 29 : 28;
    }
    else if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
    {
        diasEnMes = 30;
    }

    if (dia < 1 || dia > diasEnMes)
        return false;

    return true;
}

bool ValidarHora(const string &hora){
    if (hora.length() != 5 || hora[2] != ':')
    {
        cerr << "Formato de hora invalido. Use HH:MM." << endl;
        return false;
    }

    // Extraer horas y minutos
    int horas = stoi(hora.substr(0, 2));
    int minutos = stoi(hora.substr(3, 2));

    // Validar rango de horas y minutos
    if (horas < 8 || horas > 17 || minutos < 0 || minutos > 59)
    {
        cerr << "Hora invalida. Asegurese de que las horas esten entre 08 y 17 y los minutos entre 00 y 59." << endl;
        return false;
    }
    return true;
}

void Pedirdatos(cita &nuevaCita){
    do{
        cout<<"Ingrese la cedula del paciente: ";
        cin>>nuevaCita.cedPaciente;
    } while (!ValidarCedula(nuevaCita.cedPaciente)); 
        cout<<"Ingrese el nombre del paciente: ";
        cin>>nuevaCita.nombrePaciente;
        cout<<"Ingrese el apellido del paciente: ";
        cin>>nuevaCita.apellidoPaciente;
do{
        cout<<"Ingrese la fecha de la cita (DD-MM-YYYY): ";
        cin>>nuevaCita.fecha;
        if (!FechaValida(nuevaCita.fecha)){
            cout << "La Fecha ingresada es invalida. Intente nuevamente." << endl;
        }
    } while (!FechaValida(nuevaCita.fecha));      
    do{
        cout<<"Ingrese la hora de la cita (HH:MM): ";
        cin>>nuevaCita.hora;
    } while(!ValidarHora(nuevaCita.hora));
    cout<<"Ingrese la especialidad: ";
    cin>>nuevaCita.especialidad;
    cout<<"Ingrese el nombre del medico: ";
    cin>>nuevaCita.nombreMedico;
    cout<<"Ingrese el estado de la cita: ";
    cin>>nuevaCita.estadoCita;
};

int main(){
    cita nuevaCita;
    char opcion;
    cout << "***************************************************" << endl;
    cout << "| Bienvenido al sistema de agendamiento de citas |"  << endl;
    cout << "***************************************************" << endl;
    cout << "                                                   " << endl;
    cout << "Por favor, ingrese los datos para agendar su cita." << endl;
    cout << "                                                   " << endl;
    do{
        do{
        Pedirdatos(nuevaCita);
        cout << "Resumen de datos ingresados:" << endl;
        cout << "Cedula: " << nuevaCita.cedPaciente << endl;
        cout << "Nombre: " << nuevaCita.nombrePaciente << endl;
        cout << "Apellido: " << nuevaCita.apellidoPaciente << endl;
        cout << "Fecha: " << nuevaCita.fecha << endl;
        cout << "Hora: " << nuevaCita.hora << endl;
        cout << "Especialidad: " << nuevaCita.especialidad << endl;
        cout << "Nombre del Medico: " << nuevaCita.nombreMedico << endl;
        cout << "Estado de la Cita: " << nuevaCita.estadoCita << endl;
        cout << "Todos los datos son correctos.Desea registrar esta cita? (S es si /N volver a ingresar): ";
        cin>> opcion;
        opcion = toupper(opcion);
    }while(opcion != 'S'|| opcion == 's'); 
if (ValidarDatos(nuevaCita) && FechaValida(nuevaCita.fecha) && ValidarHora(nuevaCita.hora)){
            RegistrarCita(nuevaCita);
        }else{
            cout << "Error al registrar la cita. Verifique los datos ingresados." << endl;
        }
        cout << "¿Desea registrar otra cita? (S/N): ";
        cin >> opcion;
        opcion = toupper(opcion);
    }while (opcion == 'S' || opcion == 's');
    return 0;
}