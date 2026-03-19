#include <pybind11/pybind11.h>
#include <string>
#include <thread>  // Para manejar hilos
#include <chrono>  // Para manejar tiempo

// Simulación de una tarea pesada (ej: compilar un binario o cifrar)
std::string tarea_pesada_shadow(int segundos) {
    // Simulamos trabajo intenso durmiendo el hilo
    std::this_thread::sleep_for(std::chrono::seconds(segundos));
    return "Tarea de " + std::to_string(segundos) + "s completada en el plano astral.";
}

PYBIND11_MODULE(shadow_core, m) {
    // El secreto: permitir que Python suelte el GIL (Global Interpreter Lock)
    // para que otros hilos de Python puedan correr mientras C++ trabaja.
    m.def("tarea_pesada", &tarea_pesada_shadow, pybind11::call_guard<pybind11::gil_scoped_release>());
}

