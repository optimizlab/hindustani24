let activeTab = 'overview';
let healthData = null;

function apiBase() {
  return document.getElementById('apiBase').value.trim().replace(/\/+$/, '');
}

async function apiGet(path) {
  const res = await fetch(`${apiBase()}${path}`);
  return res.json();
}

async function apiPost(path, body) {
  const res = await fetch(`${apiBase()}${path}`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  });
  return res.json();
}

async function checkHealth() {
  const badge = document.getElementById('healthBadge');
  badge.className = 'status-pill';
  badge.textContent = 'Checking...';
  try {
    const data = await apiGet('/health.php');
    if (data && data.success) {
      healthData = data;
      badge.className = 'status-pill ok';
      badge.textContent = `Connected (${data.prefix}*)`;
    } else {
      healthData = null;
      badge.className = 'status-pill err';
      badge.textContent = typeof data === 'string' ? data : (data.error || 'DB Config Needed');
    }
  } catch (err) {
    healthData = null;
    badge.className = 'status-pill err';
    badge.textContent = 'Unreachable / Config Needed';
  }
  if (activeTab === 'overview') renderOverview();
}

function switchTab(tab, btn) {
  activeTab = tab;
  document.querySelectorAll('.nav-btn').forEach(b => b.classList.remove('active'));
  if (btn) btn.classList.add('active');
  renderTab();
}

async function renderTab() {
  if (activeTab === 'overview') return renderOverview();
  if (activeTab === 'sources') return renderSources();
  if (activeTab === 'news') return renderNews();
  if (activeTab === 'categories') return renderCategories();
  if (activeTab === 'videos') return renderVideos();
  if (activeTab === 'classifieds') return renderClassifieds();
  if (activeTab === 'moderation') return renderModeration();
}

function renderOverview() {
  const c = healthData?.counts || { categories: '-', sources: '-', news: '-' };
  document.getElementById('mainView').innerHTML = `
    <div class="grid-cards">
      <div class="stat-card"><div>Categories (h24_categories)</div><div class="stat-val">${c.categories}</div></div>
      <div class="stat-card"><div>News Sources (h24_sources)</div><div class="stat-val">${c.sources}</div></div>
      <div class="stat-card"><div>Published News (h24_news)</div><div class="stat-val">${c.news}</div></div>
    </div>
    <div class="panel">
      <h2>Quick Setup Checklist</h2>
      <p style="font-size:13.5px;line-height:1.6;color:var(--muted);">
        1. Import <code>api/db_tables.sql</code> into MySQL/MariaDB (all tables use the <code>h24_</code> prefix).<br/>
        2. Rename <code>api/db.config.prod.php.example</code> to <code>api/db.config.prod.php</code> with your DB credentials.<br/>
        3. Open <strong>News Sources (URIs)</strong> to add your base URIs and RSS feeds.<br/>
        4. The Flutter app connects automatically to <code>${apiBase()}</code>.
      </p>
    </div>
  `;
}

async function renderSources() {
  let rows = [];
  try {
    const res = await apiGet('/sources/list.php?limit=100');
    rows = res.sources || [];
  } catch (_) {}

  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Add News Source Base URI (h24_sources)</h2>
      <div class="form-grid">
        <input id="srcName" placeholder="Source Name (e.g. Dainik Bhaskar)" />
        <input id="srcUri" placeholder="Base URI (https://www.bhaskar.com)" />
        <input id="srcFeed" placeholder="RSS / Feed URL (optional)" />
        <select id="srcCat">
          <option value="india">India (भारत)</option>
          <option value="world">World (दुनिया)</option>
          <option value="sports">Sports (खेल)</option>
          <option value="entertainment">Entertainment (मनोरंजन)</option>
          <option value="business">Business (बिज़नेस)</option>
          <option value="tech">Tech (टेक्नोलॉजी)</option>
        </select>
        <select id="srcLang">
          <option value="hi">Hindi (hi)</option>
          <option value="en">English (en)</option>
        </select>
      </div>
      <button class="btn" onclick="addSource()">+ Add News Source</button>
    </div>
    <div class="panel">
      <h2>Active News Sources (${rows.length})</h2>
      <table>
        <thead><tr><th>Name</th><th>Base URI</th><th>Category</th><th>Lang</th><th>Action</th></tr></thead>
        <tbody>
          ${rows.map(s => `
            <tr>
              <td><strong>${s.name}</strong></td>
              <td><a href="${s.base_uri}" target="_blank">${s.base_uri}</a></td>
              <td><span class="badge">${s.category}</span></td>
              <td>${s.language}</td>
              <td><button class="btn danger" onclick="delSource('${s.id}')">Delete</button></td>
            </tr>
          `).join('') || '<tr><td colspan="5">No sources yet or DB not configured.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

async function addSource() {
  const name = document.getElementById('srcName').value.trim();
  const base_uri = document.getElementById('srcUri').value.trim();
  if (!name || !base_uri) return alert('Source Name and Base URI are required.');
  await apiPost('/sources/create.php', {
    name,
    base_uri,
    feed_url: document.getElementById('srcFeed').value.trim() || base_uri,
    category: document.getElementById('srcCat').value,
    language: document.getElementById('srcLang').value,
  });
  renderSources();
}

async function delSource(id) {
  await apiPost(`/sources/delete.php?id=${encodeURIComponent(id)}`, { id });
  renderSources();
}

async function renderNews() {
  let rows = [];
  try {
    const res = await apiGet('/news/list.php?limit=50');
    rows = res.news || [];
  } catch (_) {}

  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Publish News Article (h24_news)</h2>
      <div class="form-grid">
        <input id="nTitle" placeholder="Headline (Hindi or English)" />
        <input id="nSource" placeholder="Source Name (e.g. Hindustani24 Bureau)" />
        <input id="nUrl" placeholder="Original Article URL" />
        <input id="nImg" placeholder="Image URL (https://...)" />
        <select id="nCat">
          <option value="india">India</option>
          <option value="world">World</option>
          <option value="sports">Sports</option>
          <option value="entertainment">Entertainment</option>
          <option value="business">Business</option>
          <option value="tech">Tech</option>
        </select>
        <select id="nLang">
          <option value="hi">Hindi (hi)</option>
          <option value="en">English (en)</option>
        </select>
      </div>
      <textarea id="nBody" rows="3" placeholder="Article summary / full content..." style="margin-bottom:10px;"></textarea>
      <label style="font-size:13px;margin-right:16px;"><input type="checkbox" id="nBreaking" /> Breaking News</label>
      <label style="font-size:13px;margin-right:16px;"><input type="checkbox" id="nHero" /> Featured Hero</label>
      <button class="btn" onclick="addNews()">Publish Article</button>
    </div>
    <div class="panel">
      <h2>Published Articles (${rows.length})</h2>
      <table>
        <thead><tr><th>Headline</th><th>Source</th><th>Cat / Lang</th><th>Flags</th><th>Action</th></tr></thead>
        <tbody>
          ${rows.map(n => `
            <tr>
              <td><strong>${n.title}</strong></td>
              <td>${n.source_name}</td>
              <td><span class="badge">${n.category}</span> ${n.language}</td>
              <td>${n.is_breaking ? '<span class="badge red">LIVE</span>' : ''}</td>
              <td><button class="btn danger" onclick="delNews('${n.id}')">Delete</button></td>
            </tr>
          `).join('') || '<tr><td colspan="5">No articles yet.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

async function addNews() {
  const title = document.getElementById('nTitle').value.trim();
  const source_name = document.getElementById('nSource').value.trim();
  const source_url = document.getElementById('nUrl').value.trim();
  if (!title || !source_name || !source_url) return alert('Title, Source Name, and URL are required.');
  const body = document.getElementById('nBody').value.trim();
  await apiPost('/news/create.php', {
    title,
    summary: body.slice(0, 180),
    content: body,
    source_name,
    source_url,
    image_url: document.getElementById('nImg').value.trim(),
    category: document.getElementById('nCat').value,
    language: document.getElementById('nLang').value,
    is_breaking: document.getElementById('nBreaking').checked ? 1 : 0,
    is_hero: document.getElementById('nHero').checked ? 1 : 0,
  });
  renderNews();
}

async function delNews(id) {
  await apiPost(`/news/delete.php?id=${encodeURIComponent(id)}`, { id });
  renderNews();
}

async function renderCategories() {
  let rows = [];
  try {
    const res = await apiGet('/categories/list.php');
    rows = res.categories || [];
  } catch (_) {}
  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Categories (h24_categories)</h2>
      <table>
        <thead><tr><th>ID</th><th>Hindi</th><th>English</th><th>Order</th></tr></thead>
        <tbody>
          ${rows.map(c => `<tr><td><code>${c.id}</code></td><td>${c.emoji} ${c.name_hi}</td><td>${c.name_en}</td><td>${c.sort_order}</td></tr>`).join('') || '<tr><td colspan="4">No categories loaded.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

async function renderVideos() {
  let rows = [];
  try {
    const res = await apiGet('/videos/list.php');
    rows = res.videos || [];
  } catch (_) {}
  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Add Video News (h24_videos)</h2>
      <div class="form-grid">
        <input id="vTitle" placeholder="Video Title" />
        <input id="vUrl" placeholder="Video Stream / MP4 URL" />
        <input id="vThumb" placeholder="Thumbnail URL" />
        <input id="vDur" placeholder="Duration (e.g. 0:45)" value="0:45" />
      </div>
      <button class="btn" onclick="addVideo()">+ Add Video</button>
    </div>
    <div class="panel">
      <h2>Videos (${rows.length})</h2>
      <table>
        <thead><tr><th>Title</th><th>Duration</th><th>Action</th></tr></thead>
        <tbody>
          ${rows.map(v => `<tr><td>${v.title}</td><td>${v.duration}</td><td><button class="btn danger" onclick="delVideo('${v.id}')">Delete</button></td></tr>`).join('') || '<tr><td colspan="3">No videos yet.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

async function addVideo() {
  const title = document.getElementById('vTitle').value.trim();
  const video_url = document.getElementById('vUrl').value.trim();
  if (!title || !video_url) return alert('Title and Video URL required.');
  await apiPost('/videos/create.php', {
    title,
    video_url,
    thumb_url: document.getElementById('vThumb').value.trim(),
    duration: document.getElementById('vDur').value.trim(),
  });
  renderVideos();
}

async function delVideo(id) {
  await apiPost(`/videos/delete.php?id=${encodeURIComponent(id)}`, { id });
  renderVideos();
}

async function renderClassifieds() {
  let rows = [];
  try {
    const res = await apiGet('/classifieds/list.php');
    rows = res.listings || [];
  } catch (_) {}
  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Jobs &amp; Classifieds (h24_classifieds)</h2>
      <table>
        <thead><tr><th>Title</th><th>Category</th><th>Price</th><th>Location</th><th>Action</th></tr></thead>
        <tbody>
          ${rows.map(l => `<tr><td>${l.title}</td><td>${l.category}</td><td>${l.price}</td><td>${l.location}</td><td><button class="btn danger" onclick="delClassified('${l.id}')">Delete</button></td></tr>`).join('') || '<tr><td colspan="5">No listings yet.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

async function delClassified(id) {
  await apiPost(`/classifieds/delete.php?id=${encodeURIComponent(id)}`, { id });
  renderClassifieds();
}

async function renderModeration() {
  let reports = [];
  try {
    const res = await apiGet('/reports/list.php');
    reports = res.reports || [];
  } catch (_) {}
  document.getElementById('mainView').innerHTML = `
    <div class="panel">
      <h2>Moderation Reports (h24_reports)</h2>
      <table>
        <thead><tr><th>Target</th><th>Reason</th><th>Status</th><th>Created</th></tr></thead>
        <tbody>
          ${reports.map(r => `<tr><td>${r.target_type}: ${r.target_id}</td><td>${r.reason}</td><td><span class="badge">${r.status}</span></td><td>${r.created_at}</td></tr>`).join('') || '<tr><td colspan="4">No reports.</td></tr>'}
        </tbody>
      </table>
    </div>
  `;
}

checkHealth();
renderOverview();
