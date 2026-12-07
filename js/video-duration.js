/* Reads each video's real duration from the file itself and writes it on the page.
   No duration is typed by hand anywhere: the number always comes from the mp4. */
(function () {
  'use strict';
  var SEL = 'a[href$=".mp4"]';

  function fmt(seconds) {
    if (!seconds || !isFinite(seconds) || seconds <= 0) return null;
    var minutes = seconds / 60;
    return (minutes >= 10 ? minutes.toFixed(1) : minutes.toFixed(1)) + ' دقيقة';
  }

  function read(url) {
    return new Promise(function (resolve) {
      var v = document.createElement('video'), done = false;
      function end(val) { if (!done) { done = true; resolve(val); } }
      v.preload = 'metadata';
      v.muted = true;
      v.addEventListener('loadedmetadata', function () { end(v.duration); });
      v.addEventListener('error', function () { end(null); });
      setTimeout(function () { end(null); }, 15000);
      v.src = url;
    });
  }

  function setText(node, text) {
    if (!node || !text) return;
    if (!/\d+(?:\.\d+)?\s*دقيقة/.test(node.textContent)) return;
    node.textContent = node.textContent.replace(/\d+(?:\.\d+)?\s*دقيقة/, text);
  }

  function targetOf(link) {
    return link.querySelector('.meta') || link.querySelector('.dt i') || link.querySelector('.dt');
  }

  function run() {
    var links = Array.prototype.slice.call(document.querySelectorAll(SEL));
    if (!links.length) return;
    Promise.all(links.map(function (link) {
      return read(link.getAttribute('href'));
    })).then(function (durations) {
      links.forEach(function (link, i) {
        var t = fmt(durations[i]);
        var slot = link.querySelector('.vdur');
        if (slot && t) { slot.textContent = t; return; }
        setText(targetOf(link), t);
      });
      totals(links, durations);
    });
  }

  /* Group totals on the videos page: each .grp heading gets the sum of its own parts. */
  function totals(links, durations) {
    var groups = document.querySelectorAll('.grp');
    if (!groups.length) return;
    Array.prototype.forEach.call(groups, function (grp) {
      var sum = 0, counted = 0, node = grp.nextElementSibling;
      while (node && !node.classList.contains('grp')) {
        if (node.classList.contains('part')) {
          var i = links.indexOf(node);
          if (i > -1 && durations[i]) { sum += durations[i]; counted++; }
        }
        node = node.nextElementSibling;
      }
      if (!counted) return;
      var sub = grp.nextElementSibling;
      while (sub && !sub.classList.contains('gsub')) sub = sub.nextElementSibling;
      if (!sub) return;
      var span = sub.querySelector('.gsum');
      if (!span) { span = document.createElement('span'); span.className = 'gsum'; sub.appendChild(span); }
      span.textContent = ' · المجموع ' + (sum / 60).toFixed(1) + ' دقيقة';
    });
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', run);
  } else {
    run();
  }
})();
