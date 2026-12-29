Sin Tiempo Limite Recompensas (v1.0.0)
======================================
Plugin standalone para MHGU (v1.4.0, Title ID 0100770008DD8000)

Que hace:
- Congela el temporizador de la pantalla de recompensas y evaluacion de talismanes
  (180s/120s al terminar o salir por submision de una mision) para que puedas revisar,
  enviar al baul y vender objetos sin limite de tiempo.
- NO afecta el reloj de mision (50 min) ni la cuenta regresiva de fin de caza (60s/20s).
- Incluye checkbox en vivo en el menu Forge (tecla Insert -> Plugin UI ->
  "Sin tiempo limite en recompensas"). Si lo desactivas en mitad de la pantalla de
  recompensas, la cuenta regresiva se reanuda limpiamente desde ese segundo.
- Guarda tu preferencia automaticamente en savedata:/no_reward_timer.ini
  (en PC: save_0/no_reward_timer.ini).

Instalacion en MHGU Recomp (PC / Android):
1. Copia la carpeta "Sin Tiempo Limite Recompensas" dentro de tu carpeta "mods/".
2. (Opcional) Si usas mods/load_order.txt, abre el juego -> F1 -> pestana Mods y
   activa "Sin Tiempo Limite Recompensas".
3. Nota: MHGU Recomp ya incluye Forge 2.0.0 integrado; no necesitas instalar
   subsdk9 ni librerias externas (100% standalone).

Instalacion en Emuladores (Ryujinx / Eden) con Forge:
1. Requiere tener instalado MHGU Forge (v1.0.0 o superior).
2. Copia el contenido de "romfs/" dentro de la carpeta de mods de tu emulador
   (debe quedar romfs/nativeNX/plugins/no_reward_timer.nro).
