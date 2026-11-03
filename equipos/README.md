# Espacios de equipo

Cada equipo tiene una carpeta propia donde registra su recorrido completo: contexto, organización, evidencias por fase, réplicas de los nodos, configuración de su servidor y entrega final. El código de referencia de cada nodo vive en `nodos/`; aquí solo se guardan adaptaciones y evidencias del equipo.

## Asignación (obligatoria antes de iniciar)

El instructor debe completar los cinco escenarios, integrantes y usuarios GitHub
antes de invitar aprendices y habilitar el trabajo. No deje los campos de entorno
vacíos al comenzar la ejecución.

| Equipo | Entorno | Nodo especialista inicial | Integrantes (usuarios GitHub) | Recibe transferencia de |
|---|---|---|---|---|
| [equipo-01](equipo-01/) | Hospital | [Nodo 1 · Ambiental](../nodos/nodo-01-ambiental/) | BurbanoQ, Chamorro, Delgado | equipos 02, 03, 04, 05 |
| [equipo-02](equipo-02/) | Hotel | [Nodo 2 · Acceso RFID](../nodos/nodo-02-acceso-rfid/) | BurbanoV, Maigual, Quiñones, Miramag | equipos 01, 03, 04, 05 |
| [equipo-03](equipo-03/) | Restaurante | [Nodo 3 · Cargas y corriente](../nodos/nodo-03-cargas-corriente/) | Chicaiza, España, Pimienta, Solarte | equipos 01, 02, 04, 05 |
| [equipo-04](equipo-04/) | Laboratorio | [Nodo 4 · Riego y caudal](../nodos/nodo-04-riego-caudal/) | Cabrera, Guevara, Salazar, Rosero | equipos 01, 02, 03, 05 |
| [equipo-05](equipo-05/) | Supermercado | [Nodo 5 · Seguridad](../nodos/nodo-05-seguridad/) | Altamirano, Lopez, Palacios | equipos 01, 02, 03, 04 |

Si el instructor cambia la correspondencia equipo–nodo, actualice esta tabla y el README de cada equipo.

## Estructura de cada equipo

```
equipo-XX/
├── README.md                          # identidad del equipo, estado de hitos, enlaces
├── ficha-entorno.md                   # necesidad, usuarios, variables, acciones, límites
├── roles-y-plan.md                    # roles, rotación, plan de trabajo por semana
├── inventario.md                      # componentes recibidos y su estado
├── bitacora.md                        # bitácora del equipo (sesiones)
├── fase-1-inicio/ … fase-6-validacion-entrega/   # evidencias de cada hito H1–H6
├── replicas/nodo-XX-*/                # réplica de cada nodo (adaptaciones + evidencias)
└── servidor/                          # configuración propia de la Raspberry Pi (sin secretos)
```
Cambio