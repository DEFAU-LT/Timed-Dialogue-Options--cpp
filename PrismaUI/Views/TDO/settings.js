
let currentBarColor = '#ffffff';
let cpHue = 0;       
let cpSat = 0;       
let cpVal = 1;       

function hsvToHex(h, s, v) {
    const f = (n) => {
        const k = (n + h / 60) % 6;
        return v - v * s * Math.max(0, Math.min(k, 4 - k, 1));
    };
    const toHex = x => Math.round(x * 255).toString(16).padStart(2, '0');
    return `#${toHex(f(5))}${toHex(f(3))}${toHex(f(1))}`;
}

function hexToHsv(hex) {
    let r = parseInt(hex.slice(1,3),16)/255;
    let g = parseInt(hex.slice(3,5),16)/255;
    let b = parseInt(hex.slice(5,7),16)/255;
    const max = Math.max(r,g,b), min = Math.min(r,g,b), d = max - min;
    let h = 0, s = max === 0 ? 0 : d / max, v = max;
    if (d !== 0) {
        switch(max) {
            case r: h = ((g - b) / d % 6) * 60; break;
            case g: h = ((b - r) / d + 2) * 60; break;
            case b: h = ((r - g) / d + 4) * 60; break;
        }
        if (h < 0) h += 360;
    }
    return { h, s, v };
}

function applyColor(hex, sendLive) {
    currentBarColor = hex;
    const swatch = document.getElementById('barColor-swatch');
    const hexInput = document.getElementById('barColor-hex');
    if (swatch) swatch.style.background = hex;
    if (hexInput && document.activeElement !== hexInput) hexInput.value = hex.toUpperCase();
    if (sendLive !== false) sendBridge({ action: "liveBarColor", value: hex });
}

function updateGradientBg() {
    const grad = document.getElementById('cp-gradient');
    if (grad) grad.style.background = `hsl(${cpHue}, 100%, 50%)`;
}

function updateCursorPos() {
    const cursor = document.getElementById('cp-cursor');
    const grad = document.getElementById('cp-gradient');
    if (!cursor || !grad) return;
    cursor.style.left = (cpSat * 100) + '%';
    cursor.style.top = ((1 - cpVal) * 100) + '%';
}

function updateHueCursor() {
    const cursor = document.getElementById('cp-hue-cursor');
    if (cursor) cursor.style.left = (cpHue / 360 * 100) + '%';
}

function pickFromGradient(e) {
    const grad = document.getElementById('cp-gradient');
    const rect = grad.getBoundingClientRect();
    cpSat = Math.max(0, Math.min(1, (e.clientX - rect.left) / rect.width));
    cpVal = Math.max(0, Math.min(1, 1 - (e.clientY - rect.top) / rect.height));
    updateCursorPos();
    applyColor(hsvToHex(cpHue, cpSat, cpVal));
}

function pickFromHue(e) {
    const hue = document.getElementById('cp-hue');
    const rect = hue.getBoundingClientRect();
    cpHue = Math.max(0, Math.min(360, ((e.clientX - rect.left) / rect.width) * 360));
    updateGradientBg();
    updateHueCursor();
    applyColor(hsvToHex(cpHue, cpSat, cpVal));
}

function setBarColorFromHex(hex) {
    if (!/^#[0-9a-fA-F]{6}$/.test(hex)) return;
    const hsv = hexToHsv(hex);
    cpHue = hsv.h; cpSat = hsv.s; cpVal = hsv.v;
    updateGradientBg();
    updateCursorPos();
    updateHueCursor();
    applyColor(hex, false);
}

function initColorPicker() {
    const grad = document.getElementById('cp-gradient');
    const hue  = document.getElementById('cp-hue');
    const hexInput = document.getElementById('barColor-hex');

    let draggingGrad = false, draggingHue = false;

    grad.addEventListener('mousedown', (e) => { draggingGrad = true; pickFromGradient(e); });
    hue.addEventListener('mousedown',  (e) => { draggingHue  = true; pickFromHue(e); });

    document.addEventListener('mousemove', (e) => {
        if (draggingGrad) pickFromGradient(e);
        if (draggingHue)  pickFromHue(e);
    });
    document.addEventListener('mouseup', () => { draggingGrad = false; draggingHue = false; });

    hexInput.addEventListener('change', () => {
        let val = hexInput.value.trim();
        if (!val.startsWith('#')) val = '#' + val;
        if (/^#[0-9a-fA-F]{6}$/.test(val)) {
            setBarColorFromHex(val);
            sendBridge({ action: "liveBarColor", value: currentBarColor });
        }
    });
}

window.syncSettings = function(jsonStr) {
    try {
        const data = JSON.parse(jsonStr);

        const set = (id, val) => {
            const el = document.getElementById(id);
            if (el) el.value = val;
        };
        const setChecked = (id, val) => {
            const el = document.getElementById(id);
            if (el) el.checked = val;
        };
        const setText = (id, text) => {
            const el = document.getElementById(id);
            if (el) el.textContent = text;
        };

        if (data.multiplier !== undefined) {
            set('multiplier', data.multiplier);
            setText('multiplier-val', parseFloat(data.multiplier).toFixed(1) + 'x');
        }
        if (data.posX !== undefined) {
            set('posX', data.posX);
            setText('posX-val', data.posX + '%');
        }
        if (data.posY !== undefined) {
            set('posY', data.posY);
            setText('posY-val', data.posY + '%');
        }
        if (data.barWidth !== undefined) {
            set('barWidth', data.barWidth);
            setText('barWidth-val', data.barWidth + 'px');
        }
        if (data.barHeight !== undefined) {
            set('barHeight', data.barHeight);
            setText('barHeight-val', data.barHeight + 'px');
        }
        if (data.barColor !== undefined) {
            setBarColorFromHex(data.barColor);
        }
        if (data.enabled !== undefined) {
            setChecked('enabled-toggle', data.enabled);
        }
        if (data.debugMode !== undefined) {
            setChecked('debug-toggle', data.debugMode);
        }
    } catch (e) {
        console.error('[TDO] syncSettings parse error:', e);
    }
};

function sendBridge(data) {
    if (window.TDO_Bridge) {
        window.TDO_Bridge(JSON.stringify(data));
    } else {
        console.error('[TDO] window.TDO_Bridge is not available!');
    }
}

function togglePreview(isOn) {
    sendBridge({ action: "togglePreview", value: isOn.toString() });
}

function saveSettings() {
    sendBridge({
        action: "save",
        multiplier: parseFloat(document.getElementById('multiplier').value),
        posX: parseInt(document.getElementById('posX').value),
        posY: parseInt(document.getElementById('posY').value),
        barWidth: parseFloat(document.getElementById('barWidth').value),
        barHeight: parseFloat(document.getElementById('barHeight').value),
        barColor: currentBarColor,
        enabled: document.getElementById('enabled-toggle').checked,
        debugMode: document.getElementById('debug-toggle').checked
    });
}

function initSettings() {
    document.getElementById('posY').addEventListener('input', (e) => {
        document.getElementById('posY-val').textContent = e.target.value + '%';
        sendBridge({ action: "liveMove", axis: "Y", value: e.target.value });
    });

    document.getElementById('posX').addEventListener('input', (e) => {
        document.getElementById('posX-val').textContent = e.target.value + '%';
        sendBridge({ action: "liveMove", axis: "X", value: e.target.value });
    });

    document.getElementById('multiplier').addEventListener('input', (e) => {
        document.getElementById('multiplier-val').textContent = parseFloat(e.target.value).toFixed(1) + 'x';
    });

    document.getElementById('barWidth').addEventListener('input', (e) => {
        document.getElementById('barWidth-val').textContent = e.target.value + 'px';
        sendBridge({ action: "liveBarSize", width: parseFloat(e.target.value), height: parseFloat(document.getElementById('barHeight').value) });
    });

    document.getElementById('barHeight').addEventListener('input', (e) => {
        document.getElementById('barHeight-val').textContent = e.target.value + 'px';
        sendBridge({ action: "liveBarSize", width: parseFloat(document.getElementById('barWidth').value), height: parseFloat(e.target.value) });
    });

    initColorPicker();
}

document.addEventListener('DOMContentLoaded', initSettings);
