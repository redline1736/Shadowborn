import pygame
import random
from game import Kingdom, MAP_W, MAP_H

TILE = 16
SCREEN = MAP_W * TILE, MAP_H * TILE

COLORS = [
    (200, 50, 50),
    (50, 200, 50),
    (50, 50, 200),
    (200, 200, 50)
]

pygame.init()
screen = pygame.display.set_mode(SCREEN)
clock = pygame.time.Clock()

world = [[-1 for _ in range(MAP_H)] for _ in range(MAP_W)]
kingdoms = []

starts = [(5,5),(34,34),(5,34),(34,5)]
for i, (x,y) in enumerate(starts):
    k = Kingdom(i, x, y)
    kingdoms.append(k)
    world[x][y] = i

running = True
while running:
    clock.tick(30)

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    for k in kingdoms:
        k.update(world, kingdoms)

    screen.fill((20,20,20))
    for x in range(MAP_W):
        for y in range(MAP_H):
            if world[x][y] != -1:
                pygame.draw.rect(
                    screen,
                    COLORS[world[x][y]],
                    (x*TILE, y*TILE, TILE, TILE)
                )

    pygame.display.flip()

pygame.quit()
