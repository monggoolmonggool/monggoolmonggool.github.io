'use strict';

(() => {
  const page = new URL(location.href);
  if (page.protocol !== 'https:' && page.protocol !== 'http:') return;

  const refreshParam = '_site_update';
  const attemptedVersion = Number(page.searchParams.get(refreshParam)?.split('-')[0]);
  if (page.searchParams.has(refreshParam)) {
    page.searchParams.delete(refreshParam);
    history.replaceState(history.state, '', page);
  }

  const loadedVersion = Date.parse(document.lastModified);
  if (!Number.isFinite(loadedVersion)) return;

  let checking = false;
  let lastCheck = 0;

  async function checkForUpdate() {
    const now = Date.now();
    if (checking || document.hidden || now - lastCheck < 1500) return;
    checking = true;
    lastCheck = now;

    try {
      const request = new URL(page.pathname, page.origin);
      request.searchParams.set('_site_check', String(now));
      const response = await fetch(request, {
        method: 'HEAD',
        cache: 'no-store',
        signal: AbortSignal.timeout(8000)
      });
      const publishedVersion = Date.parse(response.headers.get('Last-Modified') ?? '');
      if (!response.ok || !(publishedVersion > loadedVersion) ||
          publishedVersion === attemptedVersion || document.hidden) return;

      const target = new URL(location.href);
      target.searchParams.set(refreshParam, publishedVersion + '-' + Date.now());
      location.replace(target);
    } catch {
      // Keep the current page available when the version check fails.
    } finally {
      checking = false;
    }
  }

  window.addEventListener('pageshow', checkForUpdate);
  window.addEventListener('focus', checkForUpdate);
  window.addEventListener('hashchange', checkForUpdate);
  document.addEventListener('visibilitychange', checkForUpdate);
})();

