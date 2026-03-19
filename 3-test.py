import shadow_core
import threading
import time

def ejecutar_ritual():
    print("[C++] Iniciando tarea pesada de 5 segundos...")
    res = shadow_core.tarea_pesada(5)
    print(f"\n[C++] Resultado: {res}")

# Lanzamos el hilo de C++
hilo = threading.Thread(target=ejecutar_ritual)
hilo.start()

# Mientras C++ trabaja, Python sigue vivo en el hilo principal
print("[Python] Yo no estoy bloqueado. Puedo seguir haciendo cosas.")
for i in range(5):
    print(f"[Python] Animacion de carga... {i+1}")
    time.sleep(1)

hilo.join() # Esperamos a que el hilo termine antes de cerrar
print("Ritual finalizado.")

