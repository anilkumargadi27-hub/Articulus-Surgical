const $ = selector => document.querySelector(selector);
const canvas = $('canvas');
const ctx = canvas.getContext('2d');
const status = $('#status');
const blue = '#2052db', red = '#dd3038';
const empty = 0, preview = 1, raster = 2, oval = 4;
let core, fitting, pointer = null;
let cursor = null;

function message(text, error = false) {
  status.textContent = text;
  status.classList.toggle('error', error);
}

function paint() {
  const n = core.side(), shape = core.shape();
  const unit = canvas.width / (n + 1);
  const pixel = canvas.width / canvas.getBoundingClientRect().width;
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  for (let i = 0; i < n*n; i++) {
    const x = (1 + i % n)*unit, y = (1 + Math.floor(i/n))*unit;
    ctx.fillStyle = core.selected(i) ? blue : '#959eab';
    ctx.beginPath();
    ctx.arc(x, y, unit * 0.19, 0, Math.PI*2);
    ctx.fill();
    if (cursor === i) {
      ctx.strokeStyle = '#10223b';
      ctx.lineWidth = 2*pixel;
      ctx.beginPath();
      ctx.arc(x, y, unit * 0.38, 0, Math.PI*2);
      ctx.stroke();
    }
  }
  function ring(radius, color, width) {
    ctx.strokeStyle = color;
    ctx.lineWidth = width*pixel;
    ctx.beginPath();
    ctx.arc((core.centerX()+1)*unit, (core.centerY()+1)*unit, radius*unit, 0, Math.PI*2);
    ctx.stroke();
  }
  const ellipse = shape === oval;
  $('#minorRow').hidden = !ellipse;
  $('#metric').textContent = ellipse ? 'Semi-major' : 'Radius';
  if (ellipse) {
    ctx.strokeStyle = blue;
    ctx.lineWidth = 3.6*pixel;
    ctx.beginPath();
    ctx.ellipse((core.centerX()+1)*unit, (core.centerY()+1)*unit,
      core.radius()*unit, core.minorAxis()*unit,
      Math.atan2(core.axisY(), core.axisX()), 0, 2*Math.PI);
    ctx.stroke();
    $('#minor').textContent = core.minorAxis().toFixed(2);
  } else if (shape !== empty) ring(core.radius(), blue, shape === preview ? 1.6 : 3.6);
  const bounds = shape === raster && core.count();
  if (bounds) {
    ring(core.inner(), red, 1.25);
    ring(core.outer(), red, 1.25);
  }
  $('#center').textContent = shape ? [core.centerX(),core.centerY()].map(v => v.toFixed(2)).join(', ') : '—';
  $('#radius').textContent = shape ? core.radius().toFixed(2) : '—';
  $('#inner').textContent = bounds ? core.inner().toFixed(2) : '—';
  $('#outer').textContent = bounds ? core.outer().toFixed(2) : '—';
  $('#total').textContent = core.count() + ' selected';
  $('#reset').disabled = !shape && !core.count();
}

function reset() {
  pointer = cursor = null;
  core.clearGrid();
  message(fitting ? 'Select at least three points to begin.' : 'Drag on the grid to draw a circle.');
  paint();
}

function mode() {
  fitting = location.hash === '#fit';
  $('#actions').hidden = !fitting;
  document.querySelectorAll('.bounds').forEach(row => row.hidden = fitting);
  $(fitting ? '#fit' : '#raster').setAttribute('aria-current','page');
  $(fitting ? '#raster' : '#fit').removeAttribute('aria-current');
  $('h1').textContent = fitting ? 'Fit a circle or ellipse' : 'Circle rasterization';
  document.title = 'Locus · ' + $('h1').textContent;
  $('#instructions').textContent = fitting
    ? 'Select points by clicking, or use arrow keys and Space on the grid. Choose three or more for a circle, five or more for an ellipse.'
    : 'Press anywhere on the grid and drag to set the radius. Release to highlight the nearest points.';
  reset();
}

function fit() {
  const result = core.fitCircle();
  message(['Circle fitted to ' + core.count() + ' points.', 'Select at least three points.',
    'These points lie on a line. Choose a point off the line.'][result], result !== 0);
  paint();
}

function fitOval() {
  const result = core.fitEllipse();
  message(['Ellipse fitted to ' + core.count() + ' points.', 'Select at least five points.',
    'No stable ellipse. Spread points around the outline.'][result], result !== 0);
  paint();
}

function position(e) {
  const rect = canvas.getBoundingClientRect();
  const step = rect.width / (core.side()+1);
  return [(e.clientX-rect.left)/step-1, (e.clientY-rect.top)/step-1];
}

function select(x,y) {
  core.toggle(x,y);
  message(core.count() < 3 ? 'Select at least three points to begin.' : 'Choose a fit or select more points.');
  paint();
}

function bind() {
  $('#reset').onclick = reset;
  $('#generate').onclick = fit;
  $('#ellipse').onclick = fitOval;
  window.addEventListener('hashchange', mode);
  canvas.onpointerdown = e => {
    if (!e.isPrimary || e.button !== 0 || pointer !== null) return;
    cursor = null;
    if (fitting) return select(...position(e));
    pointer = e.pointerId;
    canvas.setPointerCapture(pointer);
    core.beginDrag(...position(e));
    message('Release to rasterize the circle.');
    paint();
  };
  canvas.onpointermove = e => {
    if (e.pointerId !== pointer) return;
    core.drag(...position(e));
    paint();
  };
  canvas.onpointerup = e => {
    if (e.pointerId !== pointer) return;
    pointer = null;
    core.release(...position(e));
    message(core.count() ? 'Drag again to draw a new circle.' : 'Circle outside the grid. Try a smaller radius.');
    paint();
  };
  canvas.onlostpointercapture = canvas.onpointercancel = e => {
    if (e.pointerId === pointer) reset();
  };
  window.onkeydown = e => {
    if (e.ctrlKey || e.metaKey || e.altKey) return;
    const key = e.key.toLowerCase();
    if (key === 'c') return reset();
    if (!fitting) return;
    if (key === 'g') return fit();
    if (key === 'e') return fitOval();
    if (document.activeElement !== canvas) return;
    const n = core.side();
    if (key.startsWith('arrow')) {
      e.preventDefault();
      const step = {arrowup:-n, arrowdown:n, arrowleft:-1, arrowright:1}[key];
      cursor = cursor === null ? 0 : Math.max(0, Math.min(n*n-1, cursor+step));
      paint();
    } else if (key === ' ' && cursor !== null) {
      e.preventDefault();
      select(cursor%n, Math.floor(cursor/n));
    }
  };
  new ResizeObserver(() => {
    const size = Math.round(canvas.getBoundingClientRect().width * devicePixelRatio);
    if (size > 0 && canvas.width !== size) canvas.width = canvas.height = size;
    paint();
  }).observe(canvas);
}

try {
  const response = await fetch('geometry.wasm');
  if (!response.ok) throw new Error('Module unavailable');
  core = (await WebAssembly.instantiate(await response.arrayBuffer())).instance.exports;
  bind();
  mode();
} catch {
  message('Could not load the geometry engine. Reload this page over HTTP.', true);
  document.querySelectorAll('button').forEach(button => button.disabled = true);
}
