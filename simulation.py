import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation


N = 64
ITERS = 20


try:
    donnees = np.fromfile("simulation.bin", dtype=np.uint8)
    grilles = donnees.reshape((ITERS, N, N)) #redimensionnement en matrice 3D
except FileNotFoundError:
    print("Erreur: ya pas encore le fichier lance le script C d'abord!!!!")
    exit()

fig, ax = plt.subplots()
ax.axis('off') 

mat = ax.matshow(grilles[0], cmap='binary')

def actualiser_image(frame):
    mat.set_data(grilles[frame])
    ax.set_title(f"Génération {frame + 1} / {ITERS}")
    return [mat]

anim = animation.FuncAnimation(fig, actualiser_image, frames=ITERS, interval=200, blit=False) #200ms entre chaque frame

plt.show()