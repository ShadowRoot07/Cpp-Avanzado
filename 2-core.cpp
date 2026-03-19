#include <pybind11/pybind11.h>
#include <string>
#include <sys/utsname.h>
#include <functional> // Para std::hash

// --- 1. Info del Sistema ---
std::string obtener_info_cpu() {
    struct utsname info;
    if (uname(&info) == 0) {
        return std::string(info.machine) + std::string(info.release);
    }
    return "error_hw";
}

// --- 2. Generador de Llaves de Sombra ---
std::string generar_llave_sombra(std::string semilla) {
    std::string hardware = obtener_info_cpu();
    std::string entrada_total = hardware + semilla;
    
    // Generamos un hash numérico basado en el hardware y la semilla
    std::hash<std::string> hasher;
    size_t hash_num = hasher(entrada_total);
    
    // Convertimos el número a una cadena alfanumérica de 7 caracteres
    std::string hash_str = std::to_string(hash_num).substr(0, 7);
    
    return hash_str + "_shadow";
}

// --- 3. Registro ---
PYBIND11_MODULE(shadow_core, m) {
    m.def("generar_llave_sombra", &generar_llave_sombra, "Genera una llave unica vinculada al hardware");
}

