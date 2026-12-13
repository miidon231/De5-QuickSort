/* Phát lại từng bước do chương trình C++ (run_all) sinh ra. Không tự sắp xếp. */
'use strict';

const $ = id => document.getElementById(id);
const DEFAULT_FONT = 15;
const PTR_NAMES = ['lo', 'i', 'j', 'mid', 'lt', 'gt', 'low', 'L', 'R', 'big', 'pos', 'target', 'hi'];

const state = {
  algo: null, data: null, kase: null,
  steps: [], at: 0, font: DEFAULT_FONT, pinned: false, full: false,
  playing: null, pending: null, score: [0, 0],
};

window.DE5_DATA = window.DE5_DATA || {};

/* ---------------- tải dữ liệu (dùng thẻ script để chạy được cả file://) --- */
function loadAlgo(id) {
  if (DE5_DATA[id]) return Promise.resolve(DE5_DATA[id]);
  return new Promise((resolve, reject) => {
    const s = document.createElement('script');
    s.src = `data/${id}.js`;
    s.onload = () => resolve(DE5_DATA[id]);
    s.onerror = () => reject(new Error(`Không tải được data/${id}.js — hãy chạy build.bat`));
    document.head.appendChild(s);
  });
}

/* Trạng thái đầy đủ ở mỗi bước (C++ chỉ lưu phần thay đổi) */
function expand(events) {
  let a = [], x = null, s = [];
  return events.map(e => {
    if (e.a) a = e.a;
    if (e.x) x = e.x;
    if (e.s) s = e.s;
    return { ...e, a, x, s, v: e.v || [] };
  });
}

/* ---------------- mã nguồn ------------------------------------------------ */
const esc = t => t.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
const KEYWORDS = new Set(['inline', 'int', 'void', 'double', 'long', 'bool', 'if', 'else', 'for', 'while', 'do', 'return',
  'class', 'public', 'static', 'const', 'true', 'false']);
const MACROS = new Set(['CMP', 'IF', 'SWAP', 'PUT', 'CALL', 'CALLN', 'WATCH', 'STEP']);

function paint(line) {
  return line.replace(/(\/\/.*$)|([A-Za-z_]\w*)|(\b\d+(?:\.\d+)?\b)|([<>&])/g, (m, com, word, num, sym) => {
    if (com) return `<span class="tk-com">${esc(com)}</span>`;
    if (word) {
      if (KEYWORDS.has(word)) return `<span class="tk-kw">${word}</span>`;
      if (MACROS.has(word)) return `<span class="tk-mac">${word}</span>`;
      return word;
    }
    if (num) return `<span class="tk-num">${num}</span>`;
    return esc(sym);
  });
}

/* Đoạn dòng [đầu, cuối] của một hàm/lớp, kèm khối chú thích phía trên */
function blockOf(lines, name) {
  const head = new RegExp(`^(inline\\s[^(]*\\b${name}\\s*\\(|class\\s+${name}\\b)`);
  const start = lines.findIndex(l => head.test(l));
  if (start < 0) return null;
  let depth = 0, opened = false, end = start;
  for (; end < lines.length; end++) {
    for (const c of lines[end].replace(/\/\/.*$/, '')) {
      if (c === '{') { depth++; opened = true; }
      else if (c === '}') depth--;
    }
    if (opened && depth === 0) break;
  }
  let from = start;
  while (from > 0 && lines[from - 1].startsWith('//')) from--;
  return [from, end];
}

function renderCode() {
  const src = DE5_SOURCE[state.data.source].split('\n');
  let ranges = state.data.funcs.map(f => blockOf(src, f)).filter(Boolean).sort((a, b) => a[0] - b[0]);
  if (state.full || !ranges.length) ranges = [[0, src.length - 1]];
  const html = [];
  ranges.forEach(([from, to], k) => {
    if (k) html.push('<div class="ln gap"><span class="no">⋮</span><span class="src"> </span></div>');
    for (let i = from; i <= to; i++)
      html.push(`<div class="ln" data-l="${i + 1}"><span class="no">${i + 1}</span><span class="src">${paint(src[i])}</span></div>`);
  });
  $('code').innerHTML = html.join('');
  $('fileName').textContent = `src/${state.data.source}.hpp`;
}

function setFont(px) {
  state.font = Math.min(34, Math.max(8, px));
  $('code').style.fontSize = state.font + 'px';
}

let homeTimer;

/* Quay về góc nhìn chuẩn: cỡ chữ mặc định, đầu dòng, dòng đang chạy ở giữa */
function homeView(smooth = true) {
  if (!state.pinned) setFont(DEFAULT_FONT);
  const box = $('code'), cur = box.querySelector('.ln.cur');
  const top = cur ? cur.offsetTop - box.offsetTop - box.clientHeight / 2 + cur.offsetHeight / 2 : box.scrollTop;
  clearTimeout(homeTimer);
  box.scrollTo({ left: 0, top, behavior: smooth ? 'smooth' : 'auto' });
  // Một số trình duyệt / máy chiếu không chạy hiệu ứng trượt: chốt lại vị trí sau đó
  if (smooth) homeTimer = setTimeout(() => box.scrollTo({ left: 0, top, behavior: 'instant' }), 450);
}

/* ---------------- vẽ mảng ------------------------------------------------- */
function varsMap(step) { return Object.fromEntries(step.v.map(([n, v]) => [n, Number(v)])); }

function frameRange(step) {
  const top = step.s[step.s.length - 1] || '';
  const m = top.match(/\((-?\d+), (-?\d+)\)$/);
  return m ? [Number(m[1]), Number(m[2])] : null;
}

/* Chỉ số đang được so sánh, đọc từ biểu thức như "a[j] <= p" */
function comparedIndices(step, V) {
  if (step.k !== 'C') return [];
  const out = [];
  for (const m of step.t.matchAll(/(?:\ba|\bnums)\[([^\]]+)\]/g)) {
    const e = m[1].match(/^\s*([A-Za-z]+|\d+)\s*(?:([+-])\s*(\d+))?\s*$/);
    if (!e) continue;
    let v = /^\d+$/.test(e[1]) ? Number(e[1]) : V[e[1]];
    if (e[2]) v += (e[2] === '+' ? 1 : -1) * Number(e[3]);
    if (Number.isInteger(v)) out.push(v);
  }
  return out;
}

function cellsHtml(arr, ranks, decorate) {
  const max = Math.max(1, ranks.size - 1);
  return arr.map((v, i) => {
    const d = decorate(i);
    const h = 8 + Math.round(34 * ((ranks.get(v) ?? 0) / max));
    const text = String(v);
    return `<div class="cell ${d.cls.join(' ')}"><div class="bar" style="height:${h}px"></div>` +
      `<div class="val ${text.length > 4 ? 'long' : ''}">${text}</div><div class="idx">${i}</div>` +
      `<div class="ptr">${d.ptr}</div></div>`;
  }).join('');
}

function renderArray(step) {
  const box = $('arrayBox');
  if (state.data.id === 'lc50') { renderPow(step); return; }
  if (state.data.noArray) { renderScalar(step); return; }
  const arr = step.a;
  if (!arr.length) { box.innerHTML = '<div class="cap">Mảng rỗng: không có phần tử nào.</div>'; return; }

  const V = varsMap(step), range = frameRange(step), id = state.data.id;
  const ranks = new Map([...new Set(arr)].sort((a, b) => a - b).map((v, i) => [v, i]));
  const cmp = new Set(comparedIndices(step, V));
  const mark = new Set(step.m || []);
  const threeWay = ('lt' in V && 'gt' in V) || ('low' in V && 'gt' in V);
  const low = 'lt' in V ? V.lt : V.low;
  const lomuto = ['co_dinh', 'ngau_nhien', 'median3'].includes(id);
  const ptrNames = PTR_NAMES.concat(id === 'merge' ? ['k'] : []);
  const frameLo = range ? range[0] : 0, frameHi = range ? range[1] : arr.length - 1;

  const cells = cellsHtml(arr, ranks, i => {
    const cls = [], ptr = [];
    if (step.k !== 'E' && range && (i < range[0] || i > range[1])) cls.push('outside');
    if (threeWay && i >= frameLo && i <= frameHi) {
      if (i < low) cls.push('lt');
      else if (i < V.i) cls.push('eq');
      else if (i > V.gt) cls.push('gt');
    }
    if ('size' in V && i >= V.size) cls.push('done');
    if (lomuto && 'p' in V && i === frameHi && arr[i] === V.p) cls.push('pivot');
    if (cmp.has(i)) cls.push('cmp');
    if (mark.has(i) && !step.t.startsWith('Ghi vào mảng phụ')) cls.push('mark');
    if (step.k !== 'E') for (const n of ptrNames) if (V[n] === i) ptr.push(n);
    return { cls, ptr: ptr.join('<br>') };
  });

  let legend = '';
  if (threeWay) {
    const names = 'low' in V ? ['số 0', 'số 1', 'số 2'] : ['nhỏ hơn chốt', 'bằng chốt', 'lớn hơn chốt'];
    legend = `<div class="legend"><span><i style="background:var(--lt)"></i>${names[0]}</span>` +
      `<span><i style="background:var(--eq)"></i>${names[1]}</span><span><i style="background:var(--gt)"></i>${names[2]}</span></div>`;
  }
  const name = id.startsWith('lc') ? 'nums' : state.data.arrayName || 'a';
  const note = name === 'a' || name === 'nums' ? 'tím: đang so sánh, hồng: vừa đổi chỗ / ghi'
    : 'bảng ghi nhớ: −1 = chưa tính, hồng: vừa ghi vào bảng';
  box.innerHTML = `<div class="cap">${name === 'a' || name === 'nums' ? 'Mảng' : 'Bảng'} ${name} (${note})</div>${cells}${legend}`;

  const aux = $('auxBox');
  if (step.x) {
    const all = new Map([...new Set(arr.concat(step.x))].sort((a, b) => a - b).map((v, i) => [v, i]));
    aux.innerHTML = '<div class="cap">Mảng phụ aux</div>' + cellsHtml(step.x, all, i => ({
      cls: (step.k === 'P' && mark.has(i) && step.t.startsWith('Ghi vào mảng phụ')) ? ['mark'] : [],
      ptr: V.k === i ? 'k' : '',
    }));
  } else aux.innerHTML = '';

  renderTree(step, V, cmp, mark);
}

function renderTree(step, V, cmp, mark) {
  const box = $('treeBox'), arr = step.a;
  if (state.data.id !== 'heap' || arr.length < 2) { box.innerHTML = ''; return; }
  const levels = Math.floor(Math.log2(arr.length)) + 1, W = 620, H = levels * 62;
  const pos = i => {
    const d = Math.floor(Math.log2(i + 1)), first = 2 ** d - 1;
    return [W * (i - first + 0.5) / 2 ** d, 26 + d * 62];
  };
  const size = 'size' in V ? V.size : arr.length;
  let lines = '', nodes = '';
  arr.forEach((v, i) => {
    const [x, y] = pos(i);
    if (i) {
      const [px, py] = pos((i - 1) >> 1);
      lines += `<line x1="${px}" y1="${py}" x2="${x}" y2="${y}" stroke="#9aa9bb" ${i >= size ? 'stroke-dasharray="4 4"' : ''}/>`;
    }
    const fill = i >= size ? 'var(--done)' : mark.has(i) ? '#fbd0de' : cmp.has(i) ? '#e6dafb' : '#fff';
    nodes += `<circle cx="${x}" cy="${y}" r="20" fill="${fill}" stroke="#5d6b7a"/>` +
      `<text x="${x}" y="${y + 5}" text-anchor="middle" font-size="${String(v).length > 4 ? 9 : 15}" font-weight="700">${v}</text>`;
  });
  box.innerHTML = `<svg viewBox="0 0 ${W} ${H}" width="${W}" role="img" aria-label="Cây heap">${lines}${nodes}</svg>`;
}

/* Thuật toán không dùng mảng: hiện các biến lớn, ngăn xếp lời gọi là phần chính */
function renderScalar(step) {
  const V = step.v.length ? step.v : [['(chưa có biến)', '']];
  $('arrayBox').innerHTML = '<div class="cap">Không dùng mảng — theo dõi biến và ngăn xếp lời gọi bên dưới ' +
    `(độ sâu hiện tại: ${step.s.length - 1})</div><div class="pow">` +
    V.map(([n, v]) => `<span>${esc(n)}</span><b>${esc(String(v))}</b>`).join('') + '</div>';
  $('auxBox').innerHTML = '';
  $('treeBox').innerHTML = '';
}

function renderPow(step) {
  const V = Object.fromEntries(step.v);
  const e = V.e !== undefined ? Number(V.e) : null;
  const bin = e === null || e < 0 ? '' : ` = ${e.toString(2)}₂`;
  $('arrayBox').innerHTML = `<div class="cap">Lũy thừa bằng bình phương liên tiếp</div><div class="pow">` +
    `<span>x (cơ số hiện tại)</span><b>${V.x ?? '—'}</b>` +
    `<span>e (số mũ còn lại)</span><b>${e === null ? '—' : e}${bin}</b>` +
    `<span>r (kết quả tích lũy)</span><b>${V.r ?? '—'}</b></div>`;
  $('auxBox').innerHTML = '';
  $('treeBox').innerHTML = '';
}

/* ---------------- hiển thị một bước --------------------------------------- */
function show(i, opts = {}) {
  const steps = state.steps;
  if (!steps.length) return;
  state.at = Math.min(steps.length - 1, Math.max(0, i));
  state.pending = null;
  $('quiz').hidden = true;
  const step = steps[state.at], prev = steps[state.at - 1];

  highlight(step.l);
  if (!opts.keepView) homeView(opts.smooth !== false);

  let text = esc(step.t).replace(/ĐÚNG/g, '<span class="res-ok">ĐÚNG</span>').replace(/\bSAI\b/g, '<span class="res-bad">SAI</span>');
  if (step.k === 'E') {
    const count = k => steps.filter(s => s.k === k).length;
    const swaps = count('S') * 2 + count('P');
    const match = count('C') === state.kase.cmp && swaps === state.kase.wr && count('F') === state.kase.calls;
    text += ` <span class="${state.kase.pass ? 'res-ok' : 'res-bad'}">${state.kase.pass ? '✓ Đúng đáp án' : '✗ Sai đáp án'}</span>` +
      (match ? ' <span class="res-ok">✓ Số đếm từ các bước khớp với C++</span>' : '');
  }
  $('explain').innerHTML = text;

  renderArray(step);
  const before = prev ? Object.fromEntries(prev.v) : {};
  $('vars').innerHTML = step.v.map(([n, v]) =>
    `<span class="chip ${prev && before[n] !== v ? 'changed' : ''}">${n} = ${v}</span>`).join('');
  $('stack').innerHTML = step.s.map(f => `<li>${esc(f)}</li>`).join('') || '<li>(không có)</li>';
  $('nCmp').textContent = step.c;
  $('nWr').textContent = step.w;
  $('nCall').textContent = step.n;
  $('stepNo').textContent = `${state.at + 1}/${steps.length}`;
  $('scrub').value = state.at;

  const log = $('log');
  log.querySelector('.cur')?.classList.remove('cur');
  const li = log.children[state.at];
  if (li) { li.classList.add('cur'); log.scrollTop = li.offsetTop - log.offsetTop - log.clientHeight / 2; }
  history.replaceState(null, '', `#${state.data.id}/${state.kase.id}/${state.at + 1}`);
}

function highlight(line) {
  const box = $('code');
  box.querySelector('.ln.cur')?.classList.remove('cur');
  if (line) box.querySelector(`.ln[data-l="${line}"]`)?.classList.add('cur');
}

/* ---------------- điều khiển ---------------------------------------------- */
function forward() {
  if (state.at >= state.steps.length - 1) { stop(); return; }
  const next = state.steps[state.at + 1];
  if ($('chkPractice').checked && !state.playing && state.pending === null && 'CIS'.includes(next.k)) {
    ask(next);
    return;
  }
  show(state.at + 1);
}

/* Chế độ luyện dò tay: hiện dòng sắp chạy, người học đoán trước */
function ask(next) {
  state.pending = next;
  highlight(next.l);
  homeView();
  const quiz = $('quiz');
  quiz.hidden = false;
  const score = `<span style="margin-left:auto">Đúng ${state.score[0]}/${state.score[1]}</span>`;
  if (next.k === 'S') {
    quiz.innerHTML = `<b>Đoán:</b> hai vị trí nào sắp đổi chỗ? Nghĩ xong bấm <button id="reveal">Xem đáp án</button>${score}`;
    $('reveal').onclick = () => show(state.at + 1);
    return;
  }
  const expr = next.t.replace(/^(So sánh|Kiểm tra) /, '').split('  →  ')[0];
  const right = next.t.endsWith('ĐÚNG');
  quiz.innerHTML = `<b>Đoán:</b> <code>${esc(expr)}</code> là <button id="yes">Đúng</button><button id="no">Sai</button>${score}`;
  const answer = said => {
    state.score[1]++;
    if (said === right) state.score[0]++;
    show(state.at + 1);
    $('explain').insertAdjacentHTML('afterbegin', said === right
      ? '<span class="res-ok">Bạn đoán đúng.</span>' : '<span class="res-bad">Bạn đoán chưa đúng.</span>');
  };
  $('yes').onclick = () => answer(true);
  $('no').onclick = () => answer(false);
}

function stop() {
  clearInterval(state.playing);
  state.playing = null;
  $('play').textContent = '▶ Chạy';
}

function play() {
  if (state.playing) { stop(); return; }
  if (state.at >= state.steps.length - 1) show(0);
  state.playing = setInterval(forward, 1900 - Number($('speed').value) * 180);
  $('play').textContent = '⏸ Dừng';
}

function chooseCase(id, at = 0) {
  stop();
  state.kase = state.data.cases.find(c => c.id === id) || state.data.cases[0];
  state.steps = expand(state.kase.events);
  state.score = [0, 0];
  $('selCase').value = state.kase.id;
  $('scrub').max = state.steps.length - 1;
  $('log').innerHTML = state.steps.map((s, i) => `<li data-i="${i}">${i + 1}. ${esc(s.t)}</li>`).join('');
  show(at, { smooth: false });
}

async function chooseAlgo(id, caseId, at = 0) {
  stop();
  try { state.data = await loadAlgo(id); }
  catch (e) { $('explain').textContent = e.message; return; }
  $('selAlgo').value = id;
  $('selCase').innerHTML = state.data.cases
    .map(c => `<option value="${c.id}">${c.name} — ${esc(c.input)}</option>`).join('');
  renderCode();
  chooseCase(caseId || state.data.cases[0].id, at);
}

/* ---------------- sự kiện ------------------------------------------------- */
$('selAlgo').onchange = e => chooseAlgo(e.target.value, state.kase?.id);
$('selCase').onchange = e => chooseCase(e.target.value);
$('chkPractice').onchange = () => { stop(); state.score = [0, 0]; show(state.at); };
$('chkFull').onchange = e => { state.full = e.target.checked; renderCode(); show(state.at, { smooth: false }); };
$('next').onclick = () => { stop(); state.pending ? show(state.at + 1) : forward(); };
$('prev').onclick = () => { stop(); show(state.pending ? state.at : state.at - 1); };
$('first').onclick = () => { stop(); show(0); };
$('last').onclick = () => { stop(); show(state.steps.length - 1); };
$('play').onclick = play;
$('speed').oninput = () => { if (state.playing) { stop(); play(); } };
$('scrub').oninput = e => { stop(); show(Number(e.target.value), { smooth: false }); };
$('log').onclick = e => { const li = e.target.closest('li'); if (li) { stop(); show(Number(li.dataset.i)); } };
$('zoomIn').onclick = () => setFont(state.font + 2);
$('zoomOut').onclick = () => setFont(state.font - 2);
$('btnHome').onclick = () => homeView();
$('btnPin').onclick = e => {
  state.pinned = !state.pinned;
  e.currentTarget.setAttribute('aria-pressed', state.pinned);
};

const codeBox = $('code');
let overCode = false, drag = null;
$('codePane').onmouseenter = () => { overCode = true; };
$('codePane').onmouseleave = () => { overCode = false; };
codeBox.addEventListener('wheel', e => {
  if (!e.ctrlKey && !e.metaKey) return;
  e.preventDefault();                       // chỉ phóng chữ trong khung code
  setFont(state.font + (e.deltaY < 0 ? 1 : -1));
}, { passive: false });
codeBox.onpointerdown = e => {
  if (e.button !== 0 || e.pointerType === 'touch') return;
  const onScrollbar = e.offsetX > codeBox.clientWidth && e.target === codeBox;
  if (onScrollbar) return;
  clearTimeout(homeTimer);
  drag = { x: e.clientX, y: e.clientY, l: codeBox.scrollLeft, t: codeBox.scrollTop };
  codeBox.classList.add('dragging');
};
window.addEventListener('pointermove', e => {
  if (!drag) return;
  codeBox.scrollLeft = drag.l - (e.clientX - drag.x);
  codeBox.scrollTop = drag.t - (e.clientY - drag.y);
});
window.addEventListener('pointerup', () => { drag = null; codeBox.classList.remove('dragging'); });

$('splitter').onpointerdown = e => {
  e.preventDefault();
  const move = ev => $('main').style.setProperty('--code-w', Math.min(75, Math.max(20, ev.clientX / innerWidth * 100)) + '%');
  const up = () => { removeEventListener('pointermove', move); removeEventListener('pointerup', up); };
  addEventListener('pointermove', move);
  addEventListener('pointerup', up);
};

document.addEventListener('keydown', e => {
  if ((e.ctrlKey || e.metaKey) && overCode && ['+', '=', '-', '0'].includes(e.key)) {
    e.preventDefault();
    setFont(e.key === '0' ? DEFAULT_FONT : state.font + (e.key === '-' ? -1 : 1));
    return;
  }
  if (e.ctrlKey || e.metaKey || e.altKey) return;
  if (e.target.matches?.('select, input[type="range"]')) return;
  const keys = {
    ArrowRight: () => $('next').click(), ArrowLeft: () => $('prev').click(),
    Home: () => $('first').click(), End: () => $('last').click(),
    Escape: () => homeView(), ' ': play,
  };
  if (keys[e.key]) { e.preventDefault(); keys[e.key](); }
});

/* ---------------- khởi động ------------------------------------------------ */
if (!window.DE5_INDEX) {
  $('explain').textContent = 'Chưa có dữ liệu. Hãy chạy build.bat ở thư mục gốc dự án.';
} else {
  $('selAlgo').innerHTML = DE5_INDEX.map(a => `<option value="${a.id}">${a.title}</option>`).join('');
  const [algo, kase, at] = location.hash.slice(1).split('/');
  const known = DE5_INDEX.some(a => a.id === algo);
  chooseAlgo(known ? algo : DE5_INDEX[0].id, known ? kase : null, known && at ? Number(at) - 1 : 0);
}
