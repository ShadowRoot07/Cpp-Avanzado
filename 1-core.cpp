#include <pybind11/pybind11.h>
#include <string>
#include <sys/utsname.h> // Librería de sistema universal

// --- 1. Lógica de Hardware Universal ---
std::string obtener_info_cpu() {
    struct utsname info;
    if (uname(&info) == 0) {
        // Retornamos la arquitectura (ej: aarch64) y el release del kernel
        return "Arch: " + std::string(info.machine) + " | Kernel: " + std::string(info.release);
    }
    return "Error: No se pudo obtener info del sistema.";
}

// --- 2. Lógica de Seguridad Adaptada ---
std::string verificar_llave(int codigo) {
    std::string info = obtener_info_cpu();
    
    // Ahora buscamos "aarch64" (la arquitectura de tu móvil) 
    // o simplemente verificamos que la info no sea un error.
    if (codigo == 777 && info.find("aarch64") != std::string::npos) {
        return "ACCESO TOTAL: Sello de Sombra verificado por Arquitectura ARM.";
    } else {
        return "ACCESO DENEGADO: Hardware [" + info + "] o Codigo no autorizados.";
    }
}

// --- 3. Registro (No olvides poner las funciones arriba de esto) ---
PYBIND11_MODULE(shadow_core, m) {
    m.def("obtener_info_cpu", &obtener_info_cpu);
    m.def("verificar_llave", &verificar_llave);
}

