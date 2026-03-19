import shadow_core

# Simulamos una lista de archivos de tu proyecto actual
blueprints = [
    "init.lua", 
    "main.py", 
    "core.cpp", 
    "shadow_core.so", 
    "requirements.txt"
]

print("--- ESCANEANDO ESTRUCTURA DEL PROYECTO ---")
# C++ procesa toda la lista de una sola vez
resultado = shadow_core.procesar_blueprints(blueprints)
print(resultado)

potencia = shadow_core.calcular_potencia(len(blueprints))
print(f"Potencia de análisis disponible: {potencia} hps (hechizos por segundo)")

