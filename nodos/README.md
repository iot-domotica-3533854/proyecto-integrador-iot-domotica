# Subproyectos de nodo

Cada carpeta es un subproyecto técnico autónomo con la misma estructura, para facilitar el trabajo docente, la evaluación y la transferencia.

| Nodo | Carpeta | Especialista inicial |
|---|---|---|
| Nodo 1 · Medición de variables ambientales | [`nodo-01-ambiental/`](nodo-01-ambiental/) | equipo-01 |
| Nodo 2 · Control de acceso RFID | [`nodo-02-acceso-rfid/`](nodo-02-acceso-rfid/) | equipo-02 |
| Nodo 3 · Control de cargas y medición de corriente | [`nodo-03-cargas-corriente/`](nodo-03-cargas-corriente/) | equipo-03 |
| Nodo 4 · Riego, humedad del suelo y caudal | [`nodo-04-riego-caudal/`](nodo-04-riego-caudal/) | equipo-04 |
| Nodo 5 · Seguridad, cámara IP y alarma | [`nodo-05-seguridad/`](nodo-05-seguridad/) | equipo-05 |

## Estructura común de cada nodo

```
nodo-XX-nombre/
├── README.md                 # plantilla común de 9 secciones (propósito … criterios)
├── actividades.md            # procedimiento semanal, hitos, preguntas, entregables
├── criterios-aceptacion.md   # lista verificable con evidencia y validación docente
├── bitacora.md               # registro incremental del equipo especialista
├── hardware/                 # diagramas, tabla de pines, materiales, riesgos
├── firmware/                 # proyecto PlatformIO de referencia
├── pruebas/                  # matriz de pruebas y resultados en bruto
├── evidencias/               # hito-1 … hito-5
└── transferencia/            # paquete, FAQ, registro y actas de receptores
```

La carpeta del nodo contiene la versión de referencia creada por el equipo especialista. Las réplicas de otros equipos se documentan en `equipos/equipo-YY/replicas/`, sin duplicar el código salvo que se adapte.
