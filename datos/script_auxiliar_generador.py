import os

def generar_test_grande(archivo_origen, archivo_destino, lineas_objetivo=100000):
    try:
        with open(archivo_origen, 'r') as f_origen:
            lineas = f_origen.readlines()
            
        if not lineas:
            print("El archivo de origen está vacío.")
            return

        with open(archivo_destino, 'w') as f_destino:
            for i in range(lineas_objetivo):
                # Repite las líneas de test_valido usando módulo
                f_destino.write(lineas[i % len(lineas)])
                
        print(f"Se generó exitosamente {archivo_destino} con {lineas_objetivo} líneas.")
        
    except Exception as e:
        print(f"Ocurrió un error: {e}")

if __name__ == '__main__':
    origen = "test_valido.log"
    destino = "test_grande.log"
    
    # Asegurarnos de que estamos en el directorio correcto si se ejecuta desde otra parte
    directorio_actual = os.path.dirname(os.path.abspath(__file__))
    origen_path = os.path.join(directorio_actual, origen)
    destino_path = os.path.join(directorio_actual, destino)
    
    generar_test_grande(origen_path, destino_path)
