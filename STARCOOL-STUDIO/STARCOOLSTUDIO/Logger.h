<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>Carrera Infinita</title>
<style>
  * { margin: 0; padding: 0; box-sizing: border-box; }
  body {
    background: #111;
    display: flex;
    justify-content: center;
    align-items: center;
    height: 100vh;
    font-family: Arial, sans-serif;
    overflow: hidden;
    touch-action: none;
  }
  canvas {
    background: #333;
    display: block;
    max-height: 100vh;
    max-width: 100vw;
  }
  #hud {
    position: absolute;
    top: 10px;
    left: 10px;
    color: #fff;
    font-size: 18px;
    font-weight: bold;
    text-shadow: 1px 1px 2px #000;
    pointer-events: none;
  }
  #gameover {
    position: absolute;
    top: 50%;
    left: 50%;
    transform: translate(-50%, -50%);
    color: #fff;
    text-align: center;
    display: none;
    background: rgba(0,0,0,0.8);
    padding: 20px 30px;
    border-radius: 12px;
  }
  #gameover h2 { margin-bottom: 10px; color: #ff4444; }
  #gameover button {
    margin-top: 10px;
    padding: 10px 20px;
    font-size: 16px;
    background: #22c55e;
    color: #fff;
    border: none;
    border-radius: 8px;
    cursor: pointer;
  }
</style>
</head>
<body>

<div id="hud">Puntos: <span id="score">0</span></div>
<div id="gameover">
  <h2>¡Chocaste!</h2>
  <p>Puntuación: <span id="finalScore">0</span></p>
  <button onclick="reiniciar()">Jugar de nuevo</button>
</div>

<canvas id="canvas" width="400" height="700"></canvas>

<script>
const canvas = document.getElementById('canvas');
const ctx = canvas.getContext('2d');
const scoreEl = document.getElementById('score');
const gameoverEl = document.getElementById('gameover');
const finalScoreEl = document.getElementById('finalScore');

const W = canvas.width;
const H = canvas.height;

// Jugador
let player = {
  x: W / 2 - 25,
  y: H - 120,
  w: 50,
  h: 90,
  speed: 6,
  velX: 0,
  targetX: W / 2 - 25
};

// Enemigos
let enemies = [];
let score = 0;
let gameOver = false;
let frame = 0;
let gameSpeed = 5;
let roadOffset = 0;

// Controles táctiles / teclado
let touching = false;
let touchX = 0;

canvas.addEventListener('touchstart', (e) => {
  e.preventDefault();
  touching = true;
  const rect = canvas.getBoundingClientRect();
  touchX = (e.touches[0].clientX - rect.left) * (W / rect.width);
});
canvas.addEventListener('touchmove', (e) => {
  e.preventDefault();
  const rect = canvas.getBoundingClientRect();
  touchX = (e.touches[0].clientX - rect.left) * (W / rect.width);
});
canvas.addEventListener('touchend', () => { touching = false; });

window.addEventListener('keydown', (e) => {
  if (e.key === 'ArrowLeft' || e.key === 'a') player.velX = -player.speed;
  if (e.key === 'ArrowRight' || e.key === 'd') player.velX = player.speed;
});
window.addEventListener('keyup', () => { player.velX = 0; });

// Generar enemigos
function spawnEnemy() {
  const lane = Math.floor(Math.random() * 3); // 0,1,2
  const x = 40 + lane * ((W - 80) / 3) + 10;
  enemies.push({
    x: x,
    y: -100,
    w: 50,
    h: 90,
    color: ['#e11d48', '#f59e0b', '#3b82f6', '#a855f7'][Math.floor(Math.random() * 4)]
  });
}

// Dibujar carretera
function drawRoad() {
  ctx.fillStyle = '#2a2a2a';
  ctx.fillRect(0, 0, W, H);

  // Bordes
  ctx.fillStyle = '#444';
  ctx.fillRect(20, 0, 10, H);
  ctx.fillRect(W - 30, 0, 10, H);

  // Líneas discontinuas centrales
  ctx.fillStyle = '#ddd';
  for (let i = 0; i < 3; i++) {
    const x = 40 + i * ((W - 80) / 3) + ((W - 80) / 6) - 3;
    for (let y = -100 + (roadOffset % 100); y < H; y += 100) {
      ctx.fillRect(x, y, 6, 50);
    }
  }
}

// Dibujar coche
function drawCar(x, y, w, h, color) {
  // Carrocería
  ctx.fillStyle = color;
  ctx.fillRect(x, y, w, h);
  // Parabrisas
  ctx.fillStyle = '#1e3a5f';
  ctx.fillRect(x + 6, y + 12, w - 12, 20);
  ctx.fillRect(x + 6, y + h - 30, w - 12, 18);
  // Ruedas
  ctx.fillStyle = '#111';
  ctx.fillRect(x - 4, y + 10, 6, 20);
  ctx.fillRect(x + w - 2, y + 10, 6, 20);
  ctx.fillRect(x - 4, y + h - 30, 6, 20);
  ctx.fillRect(x + w - 2, y + h - 30, 6, 20);
  // Faros
  ctx.fillStyle = '#fff59d';
  ctx.fillRect(x + 5, y + 2, 10, 6);
  ctx.fillRect(x + w - 15, y + 2, 10, 6);
}

// Bucle principal
function update() {
  if (gameOver) return;

  frame++;
  roadOffset += gameSpeed;
  score += 1;
  scoreEl.textContent = Math.floor(score / 10);

  // Aumentar velocidad gradualmente
  if (frame % 300 === 0) gameSpeed += 0.5;

  // Mover jugador con toque
  if (touching) {
    player.targetX = touchX - player.w / 2;
  }
  player.x += (player.targetX - player.x) * 0.2;
  if (player.velX !== 0 && !touching) {
    player.targetX += player.velX;
    player.x += player.velX;
  }
  // Limitar jugador
  if (player.x < 30) player.x = 30;
  if (player.x + player.w > W - 30) player.x = W - 30 - player.w;

  // Generar enemigos
  if (frame % 45 === 0) spawnEnemy();

  // Actualizar enemigos
  for (let i = enemies.length - 1; i >= 0; i--) {
    enemies[i].y += gameSpeed;
    if (enemies[i].y > H + 100) {
      enemies.splice(i, 1);
    }
  }

  // Colisiones
  for (let e of enemies) {
    if (
      player.x < e.x + e.w &&
      player.x + player.w > e.x &&
      player.y < e.y + e.h &&
      player.y + player.h > e.y
    ) {
      gameOver = true;
      finalScoreEl.textContent = Math.floor(score / 10);
      gameoverEl.style.display = 'block';
      break;
    }
  }
}

function draw() {
  drawRoad();

  // Enemigos
  for (let e of enemies) {
    drawCar(e.x, e.y, e.w, e.h, e.color);
  }

  // Jugador
  drawCar(player.x, player.y, player.w, player.h, '#22c55e');
}

function loop() {
  update();
  draw();
  requestAnimationFrame(loop);
}

function reiniciar() {
  player.x = W / 2 - 25;
  player.targetX = player.x;
  enemies = [];
  score = 0;
  frame = 0;
  gameSpeed = 5;
  roadOffset = 0;
  gameOver = false;
  gameoverEl.style.display = 'none';
  scoreEl.textContent = '0';
}

loop();
</script>
</body>
</html>
