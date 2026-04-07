let isPreviewMode = false;
let isTimerActive = false;

window.updateX = function(val) {
    const wrapper = document.getElementById('timer-wrapper');
    if (wrapper) wrapper.style.left = val + "%";
};

window.updateY = function(val) {
    const wrapper = document.getElementById('timer-wrapper');
    if (wrapper) wrapper.style.bottom = val + "%";
};

// val = "width,height" e.g. "400,7"
window.updateBarSize = function(val) {
    const parts = val.split(',');
    const width = parseFloat(parts[0]);
    const height = parseFloat(parts[1]);
    const wrapper = document.getElementById('timer-wrapper');
    const container = document.querySelector('.bar-container');
    if (wrapper) {
        wrapper.style.width = width + "px";
        wrapper.style.marginLeft = (-width / 2) + "px";
    }
    if (container) container.style.height = height + "px";
};

window.updateBarColor = function(val) {
    document.documentElement.style.setProperty('--timer-white', val);
};


window.setPreviewMode = function(isOn) {
    const wrapper = document.getElementById('timer-wrapper');
    const bar = document.getElementById('timer-bar');
    if (!wrapper || !bar) return;

    isPreviewMode = (isOn === "true" || isOn === true);

    if (isTimerActive) return;

    if (isPreviewMode) {
        bar.style.transition = 'none';
        bar.style.transform = 'scaleX(1)';
        bar.style.opacity = '0.5';
        wrapper.classList.remove('hidden');
    } else {
        bar.style.opacity = '1';
        wrapper.classList.add('hidden');
    }
};

window.startTimerUI = function(duration) {
    const wrapper = document.getElementById('timer-wrapper');
    const bar = document.getElementById('timer-bar');
    if (!wrapper || !bar) return;

    isTimerActive = true;
    isPreviewMode = false;
    bar.style.opacity = '1';
    bar.style.transition = 'none';
    bar.style.transform = 'scaleX(1)';
    wrapper.classList.remove('hidden');
    void bar.offsetWidth;
    bar.style.transition = `transform ${duration}s linear`;
    bar.style.transform = 'scaleX(0)';
};

window.stopTimerUI = function() {
    const wrapper = document.getElementById('timer-wrapper');
    const bar = document.getElementById('timer-bar');
    if (!wrapper || !bar) return;

    isTimerActive = false;
    bar.style.transition = 'none';
    bar.style.transform = 'scaleX(1)';
    wrapper.classList.add('hidden');
};
