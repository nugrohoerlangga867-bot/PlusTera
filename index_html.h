#pragma once
#include <Arduino.h>

// Halaman dashboard (dipisah dari .ino agar tidak rusak oleh preprocessor Arduino)
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Wound Monitor</title>

<style>
:root{
  --bg:#f4f6fb; --card:#ffffffcc; --text:#0f172a; --muted:#64748b;
  --line:#e2e8f0; --primary:#6366f1; --primary2:#06b6d4;
  --ok:#16a34a; --warn:#f59e0b; --bad:#ef4444;
  --shadow:0 10px 30px -12px rgba(30,41,59,.25);
}
@media (prefers-color-scheme: dark){
  :root{
    --bg:#0b1020; --card:#131a2fcc; --text:#e8ecf8; --muted:#94a3b8;
    --line:#243049; --shadow:0 10px 30px -12px rgba(0,0,0,.6);
  }
}
*{box-sizing:border-box}
body{
  margin:0; min-height:100vh; color:var(--text);
  font-family:system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;
  background:
    radial-gradient(900px 400px at 10% -10%, #6366f133, transparent 60%),
    radial-gradient(800px 400px at 100% 0%, #06b6d433, transparent 60%),
    var(--bg);
}
header{
  padding:34px 18px 70px; text-align:center; color:#fff;
  background:linear-gradient(135deg,var(--primary),var(--primary2));
  border-radius:0 0 32px 32px;
}
header h1{margin:0 0 6px; font-size:24px; letter-spacing:.3px}
header .sub{opacity:.9; font-size:14px}
.pill{
  display:inline-flex; align-items:center; gap:6px; margin-top:14px;
  padding:6px 12px; border-radius:999px; font-size:12px;
  background:#ffffff26; backdrop-filter:blur(6px);
}
.dot{width:8px;height:8px;border-radius:50%;background:#94a3b8}
.dot.on{background:#4ade80; box-shadow:0 0 0 4px #4ade8040}
.dot.off{background:#f87171}

.container{max-width:820px; margin:-44px auto 40px; padding:0 14px}
.grid{display:grid; grid-template-columns:repeat(2,1fr); gap:14px}
.card{
  background:var(--card); backdrop-filter:blur(10px);
  border:1px solid var(--line); border-radius:20px;
  padding:20px; box-shadow:var(--shadow); margin-bottom:14px;
}
.card h3{margin:0 0 14px; font-size:16px}
.label{color:var(--muted); font-size:13px; display:flex; justify-content:space-between; align-items:center}
.value{font-size:40px; font-weight:800; margin-top:10px; line-height:1}
.value .unit{font-size:16px; font-weight:600; color:var(--muted); margin-left:4px}
.v-temp{color:var(--primary)} .v-hum{color:var(--primary2)}
.badge{
  font-size:11px; font-weight:700; padding:3px 9px; border-radius:999px;
  background:#e2e8f0; color:#334155;
}
.badge.ok{background:#dcfce7;color:#166534}
.badge.warn{background:#fef3c7;color:#92400e}
.badge.bad{background:#fee2e2;color:#991b1b}
svg.spark{width:100%; height:46px; margin-top:12px; display:block}

.info{display:grid; grid-template-columns:1fr 1fr; gap:10px 16px; font-size:14px}
.info div span{display:block; color:var(--muted); font-size:12px}

/* Form */
form{display:grid; grid-template-columns:1fr 1fr; gap:12px}
form .full{grid-column:1/-1}
label{font-size:12px; color:var(--muted); display:block; margin-bottom:5px}
input,textarea,select{
  width:100%; padding:11px 12px; border-radius:12px; font:inherit; font-size:14px;
  border:1px solid var(--line); background:transparent; color:var(--text);
}
input:focus,textarea:focus,select:focus{outline:2px solid var(--primary); border-color:transparent}
.dur{display:grid; grid-template-columns:1fr 1fr; gap:8px}
.btn{
  border:0; cursor:pointer; font:inherit; font-weight:700; font-size:14px;
  padding:12px 16px; border-radius:12px; color:#fff;
  background:linear-gradient(135deg,var(--primary),var(--primary2));
  text-align:center; text-decoration:none; display:inline-block;
}
.btn:active{transform:scale(.98)}
.btn.ghost{background:transparent; color:var(--text); border:1px solid var(--line)}
.btn.small{padding:7px 12px; font-size:12px; border-radius:10px}
.btn.danger{background:var(--bad)}
.btn.ok{background:var(--ok)}

/* Patient card */
.patient{border:1px solid var(--line); border-radius:16px; padding:16px; margin-bottom:12px}
.patient.due{border-color:var(--bad); box-shadow:0 0 0 3px #ef444433}
.patient.done{opacity:.7}
.p-head{display:flex; justify-content:space-between; gap:10px; align-items:flex-start}
.p-name{font-weight:700; font-size:16px}
.p-meta{font-size:12px; color:var(--muted); margin-top:3px; line-height:1.5}
.timers{display:grid; grid-template-columns:1fr 1fr; gap:10px; margin:14px 0 10px}
.timers div{background:#6366f112; border-radius:12px; padding:10px 12px}
.timers span{display:block; font-size:11px; color:var(--muted)}
.timers b{font-size:18px; font-variant-numeric:tabular-nums}
.bar{height:8px; background:var(--line); border-radius:99px; overflow:hidden}
.bar i{display:block; height:100%; width:0; background:linear-gradient(90deg,var(--primary),var(--primary2)); transition:width .5s}
.bar i.full{background:var(--bad)}
.p-actions{display:flex; gap:8px; flex-wrap:wrap; margin-top:12px}
.empty{text-align:center; color:var(--muted); padding:18px 0; font-size:14px}

/* Toast status luka */
.toast{
  position:fixed; left:50%; top:calc(12px + env(safe-area-inset-top,0px));
  transform:translate(-50%,-140%); transition:transform .35s ease;
  width:calc(100% - 28px); max-width:460px; z-index:60;
  display:flex; gap:12px; align-items:center; justify-content:space-between;
  padding:14px 16px; border-radius:16px; color:#fff; font-size:14px; font-weight:600;
  box-shadow:var(--shadow); background:#334155;
}
.toast.show{transform:translate(-50%,0)}
.toast.dry{background:#16a34a} .toast.moist{background:#d97706} .toast.wet{background:#2563eb}
.toast button{border:0; background:#ffffff33; color:#fff; border-radius:10px; padding:6px 12px; font:inherit; font-size:12px; cursor:pointer}

/* Alert modal */
.overlay{
  position:fixed; inset:0; background:#020617b3; display:none;
  align-items:center; justify-content:center; padding:20px; z-index:50;
}
.overlay.show{display:flex}
.modal{
  background:var(--bg); color:var(--text); max-width:420px; width:100%;
  border-radius:24px; padding:26px; text-align:center;
  border:2px solid var(--bad); animation:pop .35s ease;
}
.modal .icon{font-size:46px; animation:shake .6s infinite}
.modal h2{margin:8px 0}
.modal ul{list-style:none; padding:0; margin:14px 0; text-align:left}
.modal li{padding:10px 12px; border-radius:12px; background:#ef444414; margin-bottom:8px; font-size:14px}
@keyframes pop{from{transform:scale(.85);opacity:0}to{transform:scale(1);opacity:1}}
@keyframes shake{0%,100%{transform:rotate(0)}25%{transform:rotate(-12deg)}75%{transform:rotate(12deg)}}

@media(max-width:520px){
  .value{font-size:30px}
  form{grid-template-columns:1fr}
  .timers b{font-size:15px}
}
</style>
</head>

<body>

<header>
  <h1>Wound Monitor Dashboard</h1>
  <div class="sub">ESP32-C3 &middot; AHT30 &middot; Pemantauan Luka</div>
  <div class="pill"><span class="dot" id="dotWifi"></span><span id="wifiTxt">Menghubungkan...</span></div>
</header>

<div class="container">

  <!-- SENSOR -->
  <div class="grid">
    <div class="card">
      <div class="label">Suhu Tubuh <span class="badge" id="tempBadge">--</span></div>
      <div class="value v-temp"><span id="temp">--</span><span class="unit">&deg;C</span></div>
      <svg class="spark" id="sparkT" viewBox="0 0 100 40" preserveAspectRatio="none"></svg>
    </div>
    <div class="card">
      <div class="label">Kelembaban Luka <span class="badge" id="humBadge">--</span></div>
      <div class="value v-hum"><span id="hum">--</span><span class="unit">%</span></div>
      <svg class="spark" id="sparkH" viewBox="0 0 100 40" preserveAspectRatio="none"></svg>
    </div>
  </div>

  <!-- KETERANGAN STATUS LUKA -->
  <div class="card">
    <h3>Keterangan Status Luka</h3>
    <div class="info" style="grid-template-columns:1fr;gap:12px">
      <div><span class="badge ok">Kering</span> &nbsp;kelembaban &le; 40%</div>
      <div><span class="badge warn">Lembab</span> &nbsp;kelembaban di atas 40% sampai di bawah 65%</div>
      <div><span class="badge bad">Basah</span> &nbsp;kelembaban &ge; 65%</div>
    </div>
    <p style="font-size:12px;color:var(--muted);line-height:1.6;margin:14px 0 0">
      Notifikasi muncul saat status berubah dan angkanya bertahan sekitar 30 detik.
      Sensor mengukur kelembaban udara di dekat sensor, bukan kadar air luka, jadi status ini hanya perkiraan
      dan bukan pengganti pemeriksaan tenaga kesehatan.
    </p>
  </div>

  <!-- TAMBAH PASIEN -->
  <div class="card">
    <h3>Tambah Data Pasien</h3>
    <form id="pForm">
      <div>
        <label>Nama Pasien</label>
        <input id="fName" required maxlength="40" placeholder="Nama lengkap">
      </div>
      <div>
        <label>Lokasi Luka</label>
        <input id="fLoc" maxlength="40" placeholder="mis. Lengan kiri">
      </div>
      <div class="full">
        <label>Waktu Luka Terjadi</label>
        <input id="fTime" type="datetime-local" required>
      </div>
      <div class="full">
        <label>Timer Pengingat (setelah luka terjadi)</label>
        <div class="dur">
          <input id="fHour" type="number" min="0" value="24" placeholder="Jam">
          <input id="fMin" type="number" min="0" max="59" value="0" placeholder="Menit">
        </div>
      </div>
      <div class="full">
        <label>Catatan (opsional)</label>
        <textarea id="fNote" rows="2" maxlength="100" placeholder="mis. luka sayat, sudah dibersihkan"></textarea>
      </div>
      <div class="full"><button class="btn" type="submit" style="width:100%">+ Simpan Pasien</button></div>
    </form>
  </div>

  <!-- DAFTAR PASIEN -->
  <div class="card">
    <h3>Daftar Pasien &amp; Timer Luka</h3>
    <div id="plist"><div class="empty">Memuat data...</div></div>
  </div>

  <!-- DEVICE -->
  <div class="card">
    <h3>Informasi Perangkat</h3>
    <div class="info">
      <div><span>Perangkat</span>ESP32-C3</div>
      <div><span>Sensor</span>AHT30</div>
      <div><span>WiFi</span><b id="wifi">...</b></div>
      <div><span>IP Address</span><b id="ip">--</b></div>
      <div><span>Status Sensor</span><b id="sensor">...</b></div>
      <div><span>Update Terakhir</span><b id="update">--</b></div>
    </div>
  </div>

  <div class="card">
    <h3>Manajemen Firmware</h3>
    <p style="color:var(--muted);font-size:14px;margin-top:0">Update firmware ESP32-C3 melalui WiFi.</p>
    <a class="btn" href="/update" style="display:block">BUKA ELEGANT OTA</a>
  </div>

</div>

<div class="toast" id="toast">
  <span id="toastMsg"></span>
  <button onclick="closeToast()">Tutup</button>
</div>

<!-- NOTIFIKASI TIMER -->
<div class="overlay" id="overlay">
  <div class="modal">
    <div class="icon">&#9200;</div>
    <h2>Timer Selesai!</h2>
    <div style="color:var(--muted);font-size:14px">Waktu pengingat luka berikut sudah habis:</div>
    <ul id="alertList"></ul>
    <button class="btn danger" onclick="stopAlert()" style="width:100%">Stop Notifikasi</button>
  </div>
</div>

<script>
// ---------- util ----------
const $ = id => document.getElementById(id);
const esc = s => String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const pad = n => String(n).padStart(2,'0');

function fmtDur(ms){
  if (ms < 0) ms = 0;
  let s = Math.floor(ms/1000);
  const d = Math.floor(s/86400); s %= 86400;
  const h = Math.floor(s/3600);  s %= 3600;
  const m = Math.floor(s/60);    s %= 60;
  return (d>0 ? d+'h ' : '') + pad(h)+':'+pad(m)+':'+pad(s);
}
function fmtDate(ms){
  const d = new Date(ms);
  return d.toLocaleDateString('id-ID',{day:'2-digit',month:'short',year:'numeric'}) + ' ' +
         pad(d.getHours())+':'+pad(d.getMinutes());
}

// ---------- sensor ----------
const histT = [], histH = [];
function spark(id, arr, color){
  const svg = $(id);
  if (arr.length < 2){ svg.innerHTML=''; return; }
  const min = Math.min(...arr), max = Math.max(...arr);
  const rng = (max-min) || 1;
  const pts = arr.map((v,i)=>{
    const x = (i/(arr.length-1))*100;
    const y = 36 - ((v-min)/rng)*32;
    return x.toFixed(1)+','+y.toFixed(1);
  });
  svg.innerHTML =
    '<polygon points="0,40 '+pts.join(' ')+' 100,40" fill="'+color+'" opacity=".12"/>' +
    '<polyline points="'+pts.join(' ')+'" fill="none" stroke="'+color+'" stroke-width="1.6" vector-effect="non-scaling-stroke"/>';
}

function tempBadge(t){
  const b = $('tempBadge');
  if (t === null){ b.textContent='--'; b.className='badge'; return; }
  if (t < 36)        { b.textContent='Rendah';  b.className='badge warn'; }
  else if (t <= 37.5){ b.textContent='Normal';  b.className='badge ok'; }
  else               { b.textContent='Tinggi';  b.className='badge bad'; }
}

// ---------- status kelembaban luka ----------
const thr = {dry:40, wet:65};

const humLabel = {dry:'Kering', moist:'Lembab', wet:'Basah'};
const humCss   = {dry:'badge ok', moist:'badge warn', wet:'badge bad'};
let humState = null, humPending = null, humCount = 0, lastHum = null;

function humClass(h){ return h <= thr.dry ? 'dry' : (h >= thr.wet ? 'wet' : 'moist'); }
function showHumBadge(){
  const b = $('humBadge');
  if (humState === null){ b.textContent = '--'; b.className = 'badge'; return; }
  b.textContent = humLabel[humState]; b.className = humCss[humState];
}
function updateHumStatus(h){
  lastHum = h;
  const c = humClass(h);
  if (humState === null){ humState = c; showHumBadge(); return; }
  if (c === humState){ humPending = null; humCount = 0; return; }
  if (c !== humPending){ humPending = c; humCount = 1; } else { humCount++; }
  if (humCount >= 15){            // ~30 detik stabil (15 x 2 detik)
    humState = c; humPending = null; humCount = 0;
    showHumBadge();
    const v = h.toFixed(1) + '%';
    const msg = c === 'dry'   ? 'Luka sudah KERING (kelembaban ' + v + ')'
              : c === 'wet'   ? 'Luka kembali BASAH (kelembaban ' + v + ')'
              :                 'Luka kini LEMBAB (kelembaban ' + v + ')';
    toast(msg, c);
  }
}
function humBadgeOff(){ humState = null; humPending = null; humCount = 0; showHumBadge(); }

let toastTimer = null;
function toast(msg, kind){
  const t = $('toast');
  $('toastMsg').textContent = msg;
  t.className = 'toast show ' + kind;
  beep();                          // sekali saja, tidak diulang
  clearTimeout(toastTimer);
  toastTimer = setTimeout(closeToast, 20000);
}
function closeToast(){ $('toast').className = 'toast'; }


async function updateDashboard(){
  try{
    const r = await fetch('/data', {cache:'no-store'});
    const d = await r.json();

    $('wifi').textContent   = d.wifi ? 'TERHUBUNG' : 'TERPUTUS';
    $('wifiTxt').textContent= d.wifi ? 'Online' : 'Offline';
    $('dotWifi').className  = 'dot ' + (d.wifi ? 'on' : 'off');
    $('ip').textContent     = d.ip;
    $('sensor').textContent = d.sensor ? 'ONLINE' : 'TIDAK TERDETEKSI (cek kabel)';

    if (d.sensor && d.temperature !== null){
      $('temp').textContent = d.temperature.toFixed(1);
      $('hum').textContent  = d.humidity.toFixed(1);
      tempBadge(d.temperature);
      updateHumStatus(d.humidity);
      histT.push(d.temperature); histH.push(d.humidity);
      if (histT.length > 40){ histT.shift(); histH.shift(); }
      spark('sparkT', histT, '#6366f1');
      spark('sparkH', histH, '#06b6d4');
    } else {
      $('temp').textContent = '--'; $('hum').textContent = '--';
      tempBadge(null);
      humBadgeOff();
    }
    $('update').textContent = new Date().toLocaleTimeString();
  }catch(e){
    $('wifi').textContent = 'OFFLINE';
    $('sensor').textContent = 'Tidak ada respon dari ESP32';
    $('wifiTxt').textContent = 'Offline';
    $('dotWifi').className = 'dot off';
  }
}

// ---------- pasien ----------
let patients = [];
let lastSaved = '';
let alertOpen = false;
let beepTimer = null;
let audioCtx = null;

async function loadPatients(){
  try{
    const r = await fetch('/patients', {cache:'no-store'});
    const txt = await r.text();
    if (txt !== lastSaved){
      patients = JSON.parse(txt);
      lastSaved = txt;
      renderPatients();
    }
  }catch(e){ /* abaikan */ }
}

async function savePatients(){
  const body = JSON.stringify(patients);
  try{
    const r = await fetch('/patients', {method:'POST', headers:{'Content-Type':'text/plain'}, body});
    if (!r.ok) throw new Error(await r.text());
    lastSaved = body;
  }catch(e){
    alert('Gagal menyimpan data ke ESP32: ' + e.message);
  }
}

function patientDeadline(p){ return p.woundAt + p.durMin*60000; }

function renderPatients(){
  const box = $('plist');
  if (!patients.length){
    box.innerHTML = '<div class="empty">Belum ada data pasien.</div>';
    return;
  }
  const now = Date.now();
  box.innerHTML = patients.map((p,i)=>{
    const total  = p.durMin*60000;
    const elapsed= now - p.woundAt;
    const remain = patientDeadline(p) - now;
    const due    = remain <= 0;
    const pct    = total > 0 ? Math.min(100, Math.max(0, elapsed/total*100)) : 100;
    const cls    = 'patient' + (due && !p.acked ? ' due' : '') + (p.acked ? ' done' : '');
    return `
    <div class="${cls}" data-i="${i}">
      <div class="p-head">
        <div>
          <div class="p-name">${esc(p.name)}</div>
          <div class="p-meta">
            ${p.loc ? 'Lokasi: '+esc(p.loc)+'<br>' : ''}
            Luka terjadi: ${fmtDate(p.woundAt)}<br>
            Timer: ${Math.floor(p.durMin/60)} jam ${p.durMin%60} menit
            ${p.note ? '<br>Catatan: '+esc(p.note) : ''}
          </div>
        </div>
        <span class="badge ${p.acked ? 'ok' : (due ? 'bad' : 'warn')}">
          ${p.acked ? 'Ditangani' : (due ? 'Waktu habis' : 'Berjalan')}
        </span>
      </div>
      <div class="timers">
        <div><span>Sejak luka terjadi</span><b class="t-el">${fmtDur(elapsed)}</b></div>
        <div><span>Sisa timer</span><b class="t-rm">${due ? '00:00:00' : fmtDur(remain)}</b></div>
      </div>
      <div class="bar"><i class="t-bar ${due?'full':''}" style="width:${pct}%"></i></div>
      <div class="p-actions">
        ${due && !p.acked ? `<button class="btn small ok" onclick="ack(${i})">Tandai Ditangani</button>` : ''}
        <button class="btn small ghost" onclick="extend(${i},60)">+1 Jam</button>
        <button class="btn small ghost" onclick="extend(${i},360)">+6 Jam</button>
        <button class="btn small danger" onclick="removeP(${i})">Hapus</button>
      </div>
    </div>`;
  }).join('');
}

// update angka timer tiap detik tanpa render ulang penuh
function tick(){
  const now = Date.now();
  const cards = document.querySelectorAll('.patient');
  let needFull = false;
  const dueList = [];

  patients.forEach((p,i)=>{
    const remain = patientDeadline(p) - now;
    const due = remain <= 0;
    const el = cards[i];
    if (el){
      el.querySelector('.t-el').textContent = fmtDur(now - p.woundAt);
      el.querySelector('.t-rm').textContent = due ? '00:00:00' : fmtDur(remain);
      const total = p.durMin*60000;
      const pct = total>0 ? Math.min(100,Math.max(0,(now-p.woundAt)/total*100)) : 100;
      el.querySelector('.t-bar').style.width = pct+'%';
      const isDueUi = el.classList.contains('due');
      if (due && !p.acked && !isDueUi) needFull = true;
    }
    if (due && !p.acked && !p.muted) dueList.push(p);
  });

  if (needFull) renderPatients();
  if (dueList.length) showAlert(dueList); else if (alertOpen) closeAlert(true);
}

// ---------- notifikasi ----------
function beep(){
  try{
    if (!audioCtx) return;
    const o = audioCtx.createOscillator(), g = audioCtx.createGain();
    o.type = 'sine'; o.frequency.value = 880;
    g.gain.setValueAtTime(.001, audioCtx.currentTime);
    g.gain.exponentialRampToValueAtTime(.3, audioCtx.currentTime+.05);
    g.gain.exponentialRampToValueAtTime(.001, audioCtx.currentTime+.5);
    o.connect(g); g.connect(audioCtx.destination);
    o.start(); o.stop(audioCtx.currentTime+.55);
  }catch(e){}
  if (navigator.vibrate) navigator.vibrate([300,150,300]);
}

let titleTimer = null;
function showAlert(list){
  $('alertList').innerHTML = list.map(p =>
    '<li><b>'+esc(p.name)+'</b>'+(p.loc?' &middot; '+esc(p.loc):'')+
    '<br><small>Luka terjadi '+fmtDate(p.woundAt)+'</small></li>').join('');
  if (alertOpen) return;
  alertOpen = true;
  $('overlay').classList.add('show');
  beep();
  beepTimer = setInterval(beep, 4000);
  let on = false;
  titleTimer = setInterval(()=>{ document.title = (on = !on) ? '\u23F0 TIMER SELESAI!' : 'Wound Monitor'; }, 900);
}
function closeAlert(auto){
  alertOpen = false;
  $('overlay').classList.remove('show');
  clearInterval(beepTimer); clearInterval(titleTimer);
  document.title = 'Wound Monitor';
}

async function stopAlert(){
  const now = Date.now();
  patients.forEach(p => { if (patientDeadline(p) <= now && !p.acked) p.muted = true; });
  closeAlert();            // suara & popup berhenti seketika
  await savePatients();
  renderPatients();
}

// ---------- aksi ----------
async function ack(i){ patients[i].acked = true; await savePatients(); renderPatients(); }
async function extend(i, min){
  patients[i].durMin += min; patients[i].acked = false; patients[i].muted = false;
  await savePatients(); renderPatients();
}
async function removeP(i){
  if (!confirm('Hapus data pasien "'+patients[i].name+'"?')) return;
  patients.splice(i,1); await savePatients(); renderPatients();
}

$('pForm').addEventListener('submit', async e=>{
  e.preventDefault();
  const dur = (parseInt($('fHour').value)||0)*60 + (parseInt($('fMin').value)||0);
  if (dur <= 0){ alert('Isi durasi timer minimal 1 menit.'); return; }
  if (patients.length >= 8){ alert('Maksimal 8 pasien. Hapus salah satu dulu.'); return; }
  patients.push({
    id: Date.now(),
    name: $('fName').value.trim(),
    loc: $('fLoc').value.trim(),
    woundAt: new Date($('fTime').value).getTime(),
    durMin: dur,
    note: $('fNote').value.trim(),
    acked: false
  });
  await savePatients();
  e.target.reset();
  $('fHour').value = 24; $('fMin').value = 0;
  setNow();
  renderPatients();
});

function setNow(){
  const d = new Date(Date.now() - new Date().getTimezoneOffset()*60000);
  $('fTime').value = d.toISOString().slice(0,16);
}

// aktifkan audio setelah interaksi pertama (aturan browser)
document.addEventListener('click', ()=>{
  if (!audioCtx){
    try{ audioCtx = new (window.AudioContext||window.webkitAudioContext)(); }catch(e){}
  }
}, {once:true});

// ---------- start ----------
setNow();
updateDashboard();
loadPatients();
setInterval(updateDashboard, 2000);
setInterval(loadPatients, 15000);
setInterval(tick, 1000);
</script>

</body>
</html>
)rawliteral";
