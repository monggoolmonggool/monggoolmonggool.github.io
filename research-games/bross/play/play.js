'use strict';

const canvas = document.querySelector('#canvas');
const surface = document.querySelector('#surface');
const board = surface.parentElement;
const status = document.querySelector('#status');
const sound = document.querySelector('#sound');
const canvasText = document.querySelector('#text-layer');
const context = canvasText.getContext('2d');
const font = new Image();
const coloredFonts = new Map();
const reloadAudioPath = /\.wav$/i;
context.imageSmoothingEnabled = false;

function fitBoard() {
  surface.style.setProperty('--game-scale', board.clientWidth / 720);
}
fitBoard();
new ResizeObserver(fitBoard).observe(board);

function tintedFont(red, green, blue) {
  const color = 'rgb(' + [red, green, blue].map(component => Math.round(component * 255)).join(', ') + ')';
  if (!coloredFonts.has(color)) {
    const mask = document.createElement('canvas');
    mask.width = font.width;
    mask.height = font.height;
    const drawing = mask.getContext('2d');
    drawing.drawImage(font, 0, 0);
    drawing.globalCompositeOperation = 'source-in';
    drawing.fillStyle = color;
    drawing.fillRect(0, 0, mask.width, mask.height);
    coloredFonts.set(color, mask);
  }
  return coloredFonts.get(color);
}

function tryPlaying() {
  if (sound.getAttribute('src') && sound.paused) sound.play().catch(() => {});
}

var Module = {
  canvas,
  printErr(menu) { console.error(menu); },
  onRuntimeInitialized() { status.hidden = true; },
  onAbort() {
    status.hidden = false;
    status.textContent = 'Bross could not start.';
  },
  brossClearText() { context.clearRect(0, 0, 720, 720); },
  brossText(text, x, y, red, green, blue, alpha) {
    const bitmap = tintedFont(red, green, blue);
    context.globalAlpha = Math.min(1, Math.max(0, alpha));
    let position = Math.round(x);
    for (const character of text) {
      const code = character.charCodeAt(0);
      const index = code >= 32 && code < 127 ? code - 32 : 0;
      const width = brossFontWidths[index];
      const col = (index % 16) * 32;
      const row = Math.floor(index / 16) * 32;
      context.drawImage(bitmap, col, row, width, 29, position, 720 - Math.round(y) - 22, width, 29);
      position += width;
    }
    context.globalAlpha = 1;
  },
  brossSound(filename, loop) {
    if (!filename) {
      sound.pause();
      sound.removeAttribute('src');
      return;
    }
    const track = filename.replace(reloadAudioPath, '.mp3');
    sound.loop = loop;
    if (sound.getAttribute('src') !== track) sound.setAttribute('src', track);
    tryPlaying();
  },
  brossExit() {
    sound.pause();
    sound.removeAttribute('src');
    status.hidden = false;
    status.textContent = 'Bross ended. Reload to play again.';
  }
};

canvas.addEventListener('pointerdown', () => {
  canvas.focus();
  tryPlaying();
});
window.addEventListener('keydown', event => {
  if (event.key === 'Tab' || (event.key === 'Enter' && document.activeElement !== canvas)) {
    event.stopImmediatePropagation();
    return;
  }
  tryPlaying();
}, true);

font.src = 'times-roman-24.png';
font.decode().then(() => {
  const script = document.createElement('script');
  script.src = 'bross.js';
  script.onerror = Module.onAbort;
  document.body.append(script);
}).catch(Module.onAbort);

