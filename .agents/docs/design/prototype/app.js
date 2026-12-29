const state = {
  screen: 'home',
  lang: 'hi',
  theme: 'light',
  uiState: 'loaded',
  viewport: 'standard',
  activeCat: 0,
  fontSize: 16,
  ttsPlaying: false,
  videoMode: 'list', // 'list' | 'shorts'
  searchQuery: '',
  searchScope: 'all',
  jobCat: 0,
  pollVote: null,
  bookmarked: { 0: true },
  chatInput: '',
  messages: [
    { out: false, textHi: 'नमस्ते! क्या आपका लैपटॉप अभी भी उपलब्ध है?', textEn: 'Hi! Is your laptop still available?', time: '10:12 AM' },
    { out: true, textHi: 'जी हाँ, दिल्ली साउथ एक्स में देख सकते हैं।', textEn: 'Yes, available to inspect in South Ex, Delhi.', time: '10:14 AM' },
  ],
  modal: null,
};

const SCREENS = [
  { id: 'splash', hi: 'स्प्लैश स्क्रीन', en: 'Splash Screen' },
  { id: 'onboarding', hi: 'ऑनबोर्डिंग', en: 'Onboarding' },
  { id: 'home', hi: 'होम न्यूज़ फ़ीड', en: 'Home News Feed' },
  { id: 'breaking', hi: 'ब्रेकिंग न्यूज़', en: 'Breaking News' },
  { id: 'categories', hi: 'श्रेणियाँ', en: 'Categories' },
  { id: 'article', hi: 'ख़बर विस्तार', en: 'Article Details' },
  { id: 'search', hi: 'खोजें (Search)', en: 'Global Search' },
  { id: 'videos', hi: 'वीडियो न्यूज़', en: 'Video Feed' },
  { id: 'jobs', hi: 'रोज़गार व क्लासिफाइड्स', en: 'Jobs & Classifieds' },
  { id: 'community', hi: 'समुदाय (Community)', en: 'Community' },
  { id: 'chat', hi: 'चैट (Chat)', en: 'Private Chat' },
  { id: 'profile', hi: 'मेरी प्रोफ़ाइल', en: 'Profile' },
  { id: 'settings', hi: 'सेटिंग्स', en: 'Settings' },
];

const t = (hi, en) => (state.lang === 'hi' ? hi : en);

function icon(name, size = 20, color = 'currentColor') {
  return `<img src="assets/icons/${name}.svg" width="${size}" height="${size}" alt="${name}" style="display:block;filter:${color === '#FFFFFF' ? 'brightness(0) invert(1)' : color === '#E9362B' ? 'invert(27%) sepia(93%) saturate(3012%) hue-rotate(351deg) brightness(95%) contrast(93%)' : state.theme === 'dark' ? 'brightness(0) invert(0.9)' : 'none'};" />`;
}

function pillLogo(large = false) {
  return `
    <div class="h24-pill ${large ? 'lg' : ''}">
      <span class="h24-hindi">हिंदुस्तानी</span>
      <span class="h24-num-row"><span class="h24-24">24</span><span class="h24-com">.com</span></span>
    </div>
  `;
}

const NEWS = [
  {
    id: 0,
    cat: 'भारत',
    catEn: 'India',
    titleHi: 'संसद में आज पेश होगा नया बिल, जानिए क्या है खास',
    titleEn: 'New Reform Bill Tabled in Parliament Today: Key Highlights',
    source: 'Hindustani24 Bureau',
    authorHi: 'राजेश शर्मा',
    authorEn: 'Rajesh Sharma',
    timeHi: '2 घंटे पहले • नई दिल्ली',
    timeEn: '2h ago • New Delhi',
    img: 'https://images.unsplash.com/photo-1587474260584-136574528ed5?auto=format&fit=crop&w=900&q=70',
    hero: true,
    sponsored: false,
  },
  {
    id: 1,
    cat: 'भारत',
    catEn: 'India',
    titleHi: 'डिजिटल इंडिया मिशन: ग्रामीण क्षेत्रों में हाई-स्पीड इंटरनेट विस्तार तेज़',
    titleEn: 'Digital India Push: High-Speed Broadband Expansion Accelerates in Rural Hubs',
    source: 'PTI / Hindustani24',
    timeHi: '3 घंटे पहले',
    timeEn: '3h ago',
    img: 'https://images.unsplash.com/photo-1524492412937-b28074a5d7da?auto=format&fit=crop&w=500&q=70',
  },
  {
    id: 2,
    cat: 'खेल',
    catEn: 'Sports',
    titleHi: 'टीम इंडिया की शानदार जीत, सीरीज़ पर जमाया कब्ज़ा',
    titleEn: 'Team India Clinches Series With Dominant All-Round Victory',
    source: 'H24 Sports Desk',
    timeHi: '4 घंटे पहले',
    timeEn: '4h ago',
    img: 'https://images.unsplash.com/photo-1531415074968-036ba1b575da?auto=format&fit=crop&w=500&q=70',
  },
  {
    id: 3,
    cat: 'भारत',
    catEn: 'India',
    titleHi: 'दिल्ली समेत कई राज्यों में आज भारी बारिश की संभावना, मौसम विभाग का अलर्ट',
    titleEn: 'IMD Issues Heavy Rainfall Alert Across Delhi-NCR and Northern States',
    source: 'IMD / H24 Weather',
    timeHi: '5 घंटे पहले',
    timeEn: '5h ago',
    img: 'https://images.unsplash.com/photo-1515694346937-94d85e41e6f0?auto=format&fit=crop&w=500&q=70',
  },
];

function setLang(l, btn) {
  state.lang = l;
  activateBtn(btn);
  render();
}
function setTheme(th, btn) {
  state.theme = th;
  document.documentElement.setAttribute('data-theme', th);
  activateBtn(btn);
  render();
}
function setUiState(s, btn) {
  state.uiState = s;
  activateBtn(btn);
  render();
}
function setViewport(vp, btn) {
  state.viewport = vp;
  activateBtn(btn);
  render();
}
function activateBtn(btn) {
  if (!btn) return;
  btn.parentElement.querySelectorAll('.ctrl-btn').forEach(b => b.classList.remove('active'));
  btn.classList.add('active');
}
function go(scr) {
  state.screen = scr;
  state.modal = null;
  render();
}

function renderSidebar() {
  const el = document.getElementById('screenList');
  el.innerHTML = SCREENS.map((s, i) => `
    <button class="screen-item ${state.screen === s.id ? 'active' : ''}" onclick="go('${s.id}')">
      <span><span class="screen-num">${String(i + 1).padStart(2, '0')}</span> ${state.lang === 'hi' ? s.hi : s.en}</span>
      <span>›</span>
    </button>
  `).join('');
}

function statusBar(red = false) {
  return `
    <div class="status-bar ${red ? 'red-bar' : ''}">
      <span>9:41</span>
      <span>5G • 88%</span>
    </div>
  `;
}

function bottomNav() {
  const tabs = [
    { id: 'home', icon: 'home', hi: 'होम', en: 'Home' },
    { id: 'videos', icon: 'video', hi: 'वीडियो', en: 'Videos' },
    { id: 'jobs', icon: 'jobs', hi: 'रोज़गार', en: 'Jobs' },
    { id: 'community', icon: 'community', hi: 'समुदाय', en: 'Community' },
    { id: 'profile', icon: 'profile', hi: 'प्रोफ़ाइल', en: 'Profile' },
  ];
  return `
    <nav class="bottom-nav">
      ${tabs.map(tb => {
        const active = state.screen === tb.id;
        return `
          <button class="nav-tab ${active ? 'active' : ''}" onclick="go('${tb.id}')">
            ${icon(tb.icon, 20, active ? '#E9362B' : 'currentColor')}
            <span>${t(tb.hi, tb.en)}</span>
          </button>
        `;
      }).join('')}
    </nav>
  `;
}

function wrapStateView(contentHtml) {
  if (state.uiState === 'loading') {
    return `
      <div class="pad">
        <div class="skeleton" style="height:200px;margin-bottom:14px;"></div>
        ${[1, 2, 3, 4].map(() => `
          <div style="display:flex;gap:12px;margin-bottom:12px;">
            <div class="skeleton" style="width:96px;height:76px;flex-shrink:0;"></div>
            <div style="flex:1;">
              <div class="skeleton" style="height:16px;width:90%;margin-bottom:8px;"></div>
              <div class="skeleton" style="height:16px;width:65%;margin-bottom:10px;"></div>
              <div class="skeleton" style="height:12px;width:40%;"></div>
            </div>
          </div>
        `).join('')}
      </div>
    `;
  }
  if (state.uiState === 'empty') {
    return `
      <div class="state-box">
        <div style="font-size:40px;">📭</div>
        <div style="font-weight:700;font-size:16px;">${t('यहाँ अभी कोई सामग्री नहीं है', 'Nothing to show here yet')}</div>
        <div style="font-size:13px;color:var(--text-secondary);">${t('नई ख़बरें या अपडेट देखने के लिए फ़िल्टर बदलें या रिफ़्रेश करें।', 'Try switching categories or refreshing for the latest updates.')}</div>
        <button class="btn-primary" style="width:auto;padding:9px 20px;" onclick="setUiState('loaded')">${t('रीफ़्रेश करें', 'Refresh Feed')}</button>
      </div>
    `;
  }
  if (state.uiState === 'error') {
    return `
      <div class="state-box">
        <div style="font-size:40px;">📡</div>
        <div style="font-weight:700;font-size:16px;">${t('इंटरनेट कनेक्शन उपलब्ध नहीं है', 'Unable to connect right now')}</div>
        <div style="font-size:13px;color:var(--text-secondary);">${t('आप ऑफ़लाइन कैश से सहेजी गई ख़बरें पढ़ सकते हैं।', 'Check your mobile data or read saved offline articles.')}</div>
        <div style="display:flex;gap:8px;">
          <button class="btn-primary" style="width:auto;padding:9px 18px;" onclick="setUiState('loaded')">${t('पुनः प्रयास करें', 'Retry')}</button>
          <button class="btn-outline" onclick="go('profile')">${t('ऑफ़लाइन ख़बरें', 'Offline Saved')}</button>
        </div>
      </div>
    `;
  }
  return contentHtml;
}

function renderScreen() {
  switch (state.screen) {
    case 'splash':
      return `
        ${statusBar(true)}
        <div class="screen-body" style="display:flex;flex-direction:column;justify-content:space-between;align-items:center;background:var(--bg-surface);position:relative;overflow:hidden;">
          <div style="height:40px;"></div>
          <div style="text-align:center;padding:0 24px;z-index:2;">
            ${pillLogo(true)}
            <div style="margin-top:18px;font-size:18px;font-weight:800;color:#2454B8;">
              ${t('भारत की हर खबर सबसे पहले!', 'Breaking News • Classifieds • Chat')}
            </div>
            <div style="width:140px;height:4px;background:#E9362B;border-radius:99px;margin:8px auto 22px;"></div>
            <div style="font-size:12.5px;color:var(--text-secondary);">${t('ताज़ा खबरें लोड हो रही हैं...', 'Preparing your local & national feed...')}</div>
          </div>
          <div style="width:100%;z-index:1;">
            <img src="assets/brand-red-wave.svg" style="width:100%;display:block;" alt="wave" />
          </div>
          <button class="btn-primary" style="position:absolute;bottom:22px;width:auto;padding:10px 24px;z-index:3;background:#FFFFFF;color:#E9362B;" onclick="go('onboarding')">
            ${t('शुरू करें →', 'Continue →')}
          </button>
        </div>
      `;

    case 'onboarding':
      return `
        ${statusBar()}
        <div class="screen-body pad" style="display:flex;flex-direction:column;justify-content:space-between;">
          <div>
            <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:16px;">
              ${pillLogo()}
              <button class="btn-outline" style="padding:5px 12px;font-size:12px;" onclick="go('home')">${t('बिना लॉगिन जारी रखें', 'Skip as Guest')}</button>
            </div>
            <h2 style="font-size:20px;font-weight:800;margin-bottom:6px;">${t('अपनी भाषा और शहर चुनें', 'Personalize Your Hindustani24')}</h2>
            <p style="font-size:13px;color:var(--text-secondary);margin-bottom:16px;">${t('आपकी पसंद के अनुसार ताज़ा खबरें, रोज़गार और समुदाय दिखाए जाएंगे।', 'Get breaking news, local jobs, and city communities tailored for you.')}</p>

            <div style="font-size:12.5px;font-weight:700;margin-bottom:8px;">1. ${t('भाषा (Language)', 'Preferred Language')}</div>
            <div class="chip-row" style="margin-bottom:14px;">
              <button class="chip ${state.lang === 'hi' ? 'active' : ''}" onclick="setLang('hi')">हिन्दी (Hindi)</button>
              <button class="chip ${state.lang === 'en' ? 'active' : ''}" onclick="setLang('en')">English</button>
              <button class="chip" disabled style="opacity:0.55;">मराठी (Soon)</button>
              <button class="chip" disabled style="opacity:0.55;">বাংলা (Soon)</button>
            </div>

            <div style="font-size:12.5px;font-weight:700;margin-bottom:8px;">2. ${t('राज्य और शहर', 'State & City')}</div>
            <div style="display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:14px;">
              <div style="background:var(--bg-surface);border:1px solid var(--border);padding:10px;border-radius:10px;font-size:13px;">🇮🇳 ${t('दिल्ली NCR', 'Delhi NCR')}</div>
              <div style="background:var(--bg-surface);border:1px solid var(--border);padding:10px;border-radius:10px;font-size:13px;">📍 ${t('नई दिल्ली', 'New Delhi')}</div>
            </div>

            <div style="font-size:12.5px;font-weight:700;margin-bottom:8px;">3. ${t('पसंदीदा विषय', 'Favourite Topics')}</div>
            <div style="display:flex;flex-wrap:wrap;gap:8px;margin-bottom:16px;">
              ${[
                ['ब्रेकिंग न्यूज़', 'Breaking News', true],
                ['भारत', 'India', true],
                ['क्रिकेट / खेल', 'Cricket & Sports', true],
                ['रोज़गार', 'Jobs', false],
                ['टेक्नोलॉजी', 'Technology', false],
                ['मनोरंजन', 'Entertainment', false],
              ].map(([hi, en, sel]) => `<span class="chip ${sel ? 'active' : ''}">${t(hi, en)}</span>`).join('')}
            </div>
          </div>
          <button class="btn-primary" onclick="go('home')">${t('मेरा न्यूज़ फ़ीड खोलें', 'Start Reading News')}</button>
        </div>
      `;

    case 'home': {
      const cats = [
        ['होम', 'Home'], ['भारत', 'India'], ['दुनिया', 'World'],
        ['खेल', 'Sports'], ['मनोरंजन', 'Entertainment'], ['बिज़नेस', 'Business'], ['टेक्नोलॉजी', 'Tech']
      ];
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('categories')" title="Categories">${icon('menu', 21)}</button>
          <div onclick="go('home')" style="cursor:pointer;">${pillLogo()}</div>
          <div style="display:flex;gap:2px;">
            <button class="icon-btn" onclick="go('search')" title="Search">${icon('search', 20)}</button>
            <button class="icon-btn" onclick="go('breaking')" title="Notifications">${icon('bell', 20)}<span class="notif-dot"></span></button>
          </div>
        </header>
        <div class="cat-ribbon">
          ${cats.map(([hi, en], idx) => `
            <button class="cat-tab ${state.activeCat === idx ? 'active' : ''}" onclick="state.activeCat=${idx};render();">${t(hi, en)}</button>
          `).join('')}
        </div>
        <div class="screen-body">
          <div class="breaking-ticker" onclick="go('breaking')">
            <span class="live-pill">• LIVE</span>
            <span class="ticker-text">${t('संसद में आज अहम बहस • सीधा प्रसारण देखें', 'Live: Key Debate Underway in Parliament Today')}</span>
            ${icon('chevron-right', 16)}
          </div>
          ${wrapStateView(`
            <div class="pad">
              <div class="weather-strip">
                <span>☀️ <strong>${t('नई दिल्ली', 'New Delhi')}</strong> • 24°C ${t('साफ़ मौसम', 'Clear Sky')}</span>
                <span style="color:var(--blue);font-weight:700;cursor:pointer;" onclick="go('categories')">${t('सभी श्रेणियाँ ›', 'All Categories ›')}</span>
              </div>

              <div class="hero-card" onclick="go('article')">
                <img class="hero-img" src="${NEWS[0].img}" alt="Hero" />
                <div class="hero-scrim">
                  <div class="hero-title">${t(NEWS[0].titleHi, NEWS[0].titleEn)}</div>
                  <div class="meta-row">
                    <span>🕒 ${t(NEWS[0].timeHi, NEWS[0].timeEn)}</span>
                    <span>${icon('bookmark', 18, '#FFFFFF')}</span>
                  </div>
                </div>
              </div>

              <div class="native-ad">
                <span class="ad-badge">${t('प्रायोजित • विज्ञापन', 'SPONSORED • AD')}</span>
                <div style="font-size:13.5px;font-weight:700;">${t('दिल्ली NCR में 2BHK स्मार्ट होम्स — आसान EMI पर', 'Smart 2BHK Homes in Delhi NCR — Zero Processing Fee')}</div>
                <div style="font-size:11.5px;color:var(--text-secondary);">${t('विज्ञापनदाता संदेश • पढ़ने में कोई बाधा नहीं', 'Promoted listing • Non-intrusive editorial slot')}</div>
              </div>

              ${NEWS.slice(1).map(n => `
                <article class="news-card" onclick="go('article')">
                  <img class="news-thumb" src="${n.img}" alt="thumb" />
                  <div class="news-info">
                    <div class="news-title">${t(n.titleHi, n.titleEn)}</div>
                    <div class="meta-row">
                      <span>${n.source} • ${t(n.timeHi, n.timeEn)}</span>
                      <span onclick="event.stopPropagation();state.bookmarked[${n.id}]=!state.bookmarked[${n.id}];render();">${icon('bookmark', 16, state.bookmarked[n.id] ? '#E9362B' : 'currentColor')}</span>
                    </div>
                  </div>
                </article>
              `).join('')}
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;
    }

    case 'breaking':
      return `
        ${statusBar(true)}
        <header class="app-bar" style="background:var(--red);color:#FFFFFF;border:none;">
          <button class="icon-btn" onclick="go('home')">${icon('arrow-left', 20, '#FFFFFF')}</button>
          <div style="font-weight:800;font-size:16px;">• LIVE ${t('ब्रेकिंग न्यूज़', 'Breaking News')}</div>
          <button class="icon-btn" onclick="go('settings')">${icon('bell', 20, '#FFFFFF')}</button>
        </header>
        <div class="screen-body">
          ${wrapStateView(`
            <div class="pad">
              <div style="background:var(--bg-surface);border:1px solid var(--border);border-radius:10px;padding:10px 12px;margin-bottom:14px;display:flex;justify-content:space-between;align-items:center;">
                <span style="font-size:12.5px;font-weight:600;">🔔 ${t('ताज़ा अलर्ट चालू हैं', 'Breaking Push Alerts ON')}</span>
                <span style="font-size:11.5px;color:#E9362B;font-weight:700;">${t('लाइव अपडेट', 'Auto-refresh')}</span>
              </div>
              ${[
                ['2 मिनट पहले', '2m ago', 'संसद के शीतकालीन सत्र में नए डिजिटल सुरक्षा विधेयक पर चर्चा शुरू।', 'Parliament begins debate on Digital Safety & Citizen Data Bill.'],
                ['18 मिनट पहले', '18m ago', 'RBI ने रेपो रेट पर अहम बयान जारी किया, आम आदमी को राहत की उम्मीद।', 'RBI Governor issues key statement on inflation and repo rate outlook.'],
                ['45 मिनट पहले', '45m ago', 'दिल्ली-मुंबई एक्सप्रेसवे के नए खंड का आज उद्घाटन।', 'New stretch of Delhi-Mumbai Expressway inaugurated for commuters.'],
              ].map(([tHi, tEn, hHi, hEn]) => `
                <div class="news-card" style="flex-direction:column;border-left:4px solid #E9362B;" onclick="go('article')">
                  <div style="display:flex;justify-content:space-between;align-items:center;">
                    <span class="live-pill">BREAKING</span>
                    <span style="font-size:11.5px;color:var(--text-secondary);">${t(tHi, tEn)}</span>
                  </div>
                  <div style="font-size:15px;font-weight:700;line-height:1.4;">${t(hHi, hEn)}</div>
                </div>
              `).join('')}
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;

    case 'categories':
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('home')">${icon('arrow-left', 20)}</button>
          <div style="font-weight:800;font-size:17px;">${t('श्रेणियाँ', 'Categories')}</div>
          <button class="icon-btn" onclick="go('search')">${icon('search', 20)}</button>
        </header>
        <div class="screen-body">
          ${wrapStateView(`
            <div class="pad">
              <div class="cat-grid">
                ${[
                  ['🇮🇳', 'भारत', 'India'],
                  ['🌐', 'दुनिया', 'World'],
                  ['🏆', 'खेल', 'Sports'],
                  ['🎬', 'मनोरंजन', 'Entertainment'],
                  ['📈', 'बिज़नेस', 'Business'],
                  ['💻', 'टेक्नोलॉजी', 'Tech'],
                  ['❤️', 'स्वास्थ्य', 'Health'],
                  ['🎓', 'शिक्षा', 'Education'],
                  ['🪷', 'जीवनशैली', 'Lifestyle'],
                ].map(([em, hi, en]) => `
                  <div class="cat-tile" onclick="go('home')">
                    <div class="cat-emoji">${em}</div>
                    <span>${t(hi, en)}</span>
                  </div>
                `).join('')}
              </div>

              <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;">
                <h3 style="font-size:15px;font-weight:800;">${t('लोकप्रिय खबरें', 'Popular Stories')}</h3>
                <span style="font-size:12.5px;color:var(--blue);font-weight:700;" onclick="go('home')">${t('और देखें ›', 'See all ›')}</span>
              </div>
              <div class="news-card" onclick="go('article')">
                <img class="news-thumb" src="${NEWS[1].img}" alt="popular" />
                <div class="news-info">
                  <div class="news-title">${t(NEWS[1].titleHi, NEWS[1].titleEn)}</div>
                  <div class="meta-row"><span>${t('6 घंटे पहले', '6h ago')}</span><span>${icon('bookmark', 16)}</span></div>
                </div>
              </div>
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;

    case 'article':
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('home')">${icon('arrow-left', 20)}</button>
          <div style="display:flex;gap:6px;align-items:center;">
            <button class="btn-outline" style="padding:4px 9px;font-size:12px;" onclick="state.fontSize=Math.max(14,state.fontSize-2);render();">A-</button>
            <button class="btn-outline" style="padding:4px 9px;font-size:12px;" onclick="state.fontSize=Math.min(22,state.fontSize+2);render();">A+</button>
            <button class="icon-btn" onclick="state.bookmarked[0]=!state.bookmarked[0];render();">${icon('bookmark', 20, state.bookmarked[0] ? '#E9362B' : 'currentColor')}</button>
            <button class="icon-btn">${icon('share', 20)}</button>
          </div>
        </header>
        <div class="screen-body">
          ${wrapStateView(`
            <img src="${NEWS[0].img}" style="width:100%;height:210px;object-fit:cover;" alt="Article" />
            <div class="pad">
              <div style="display:flex;gap:8px;align-items:center;margin-bottom:8px;">
                <span class="live-pill">${t('भारत', 'INDIA')}</span>
                <span style="font-size:12px;color:var(--text-secondary);">${t('2 घंटे पहले • नई दिल्ली', '2h ago • New Delhi')}</span>
              </div>
              <h1 style="font-size:20px;font-weight:800;line-height:1.38;margin-bottom:10px;">
                ${t(NEWS[0].titleHi, NEWS[0].titleEn)}
              </h1>
              <div style="display:flex;justify-content:space-between;align-items:center;padding:8px 0;border-top:1px solid var(--border);border-bottom:1px solid var(--border);margin-bottom:12px;font-size:12.5px;">
                <span><strong>Hindustani24 Bureau</strong> • ${t('राजेश शर्मा', 'Rajesh Sharma')}</span>
                <button class="btn-outline" style="padding:4px 10px;font-size:12px;" onclick="state.ttsPlaying=!state.ttsPlaying;render();">
                  ${state.ttsPlaying ? t('⏸ रोकें', '⏸ Pause') : t('🔊 सुनें (TTS)', '🔊 Listen')}
                </button>
              </div>
              <p style="font-size:${state.fontSize}px;line-height:1.68;margin-bottom:14px;">
                ${t(
                  'नई दिल्ली: संसद के वर्तमान सत्र में आज महत्वपूर्ण नीतिगत सुधार विधेयक पेश किया गया। इस विधेयक का उद्देश्य डिजिटल सेवाओं को तेज़, पारदर्शी और आम नागरिकों के लिए अधिक सुलभ बनाना है।',
                  'NEW DELHI: A landmark policy reform bill was tabled in Parliament today, aimed at making digital public infrastructure faster, more transparent, and accessible across urban and rural India.'
                )}
              </p>
              <p style="font-size:${state.fontSize}px;line-height:1.68;margin-bottom:16px;">
                ${t(
                  'विशेषज्ञों के अनुसार, इस पहल से छोटे व्यापारियों, छात्रों और स्थानीय स्टार्टअप्स को सीधा लाभ मिलेगा।',
                  'Policy analysts note that small businesses, students, and regional startups stand to benefit directly from streamlined compliance and faster connectivity.'
                )}
              </p>
              <div style="background:var(--bg-alt);padding:10px 12px;border-radius:10px;font-size:12px;margin-bottom:16px;">
                🔗 ${t('मूल स्रोत:', 'Original Source:')} <span style="color:var(--blue);font-weight:700;">hindustani24.com/india/parliament-bill</span>
              </div>
              <h3 style="font-size:15px;font-weight:800;margin-bottom:10px;">${t('संबंधित ख़बरें', 'Related News')}</h3>
              <div class="news-card" onclick="go('article')">
                <img class="news-thumb" src="${NEWS[2].img}" alt="rel" />
                <div class="news-info">
                  <div class="news-title">${t(NEWS[2].titleHi, NEWS[2].titleEn)}</div>
                  <div class="meta-row"><span>${t(NEWS[2].timeHi, NEWS[2].timeEn)}</span></div>
                </div>
              </div>
            </div>
          `)}
        </div>
      `;

    case 'search': {
      const q = state.searchQuery.trim().toLowerCase();
      const filtered = NEWS.filter(n => !q || n.titleHi.toLowerCase().includes(q) || n.titleEn.toLowerCase().includes(q));
      return `
        ${statusBar()}
        <header class="app-bar" style="gap:8px;">
          <button class="icon-btn" onclick="go('home')">${icon('arrow-left', 20)}</button>
          <input value="${state.searchQuery}" oninput="state.searchQuery=this.value;render();" placeholder="${t('ख़बरें, वीडियो, रोज़गार, समुदाय खोजें...', 'Search news, videos, jobs, communities...')}"
            style="flex:1;background:var(--bg-alt);border:1px solid var(--border);border-radius:10px;padding:8px 12px;font-size:13.5px;color:var(--text-primary);font-family:inherit;outline:none;" />
        </header>
        <div class="screen-body pad">
          <div class="chip-row" style="margin-bottom:12px;">
            ${[
              ['all', 'सभी', 'All'],
              ['news', 'ख़बरें', 'News'],
              ['videos', 'वीडियो', 'Videos'],
              ['jobs', 'रोज़गार', 'Jobs'],
              ['community', 'समुदाय', 'Communities'],
            ].map(([id, hi, en]) => `<button class="chip ${state.searchScope === id ? 'active' : ''}" onclick="state.searchScope='${id}';render();">${t(hi, en)}</button>`).join('')}
          </div>
          <div style="font-size:12px;font-weight:700;color:var(--text-secondary);margin-bottom:8px;">${t('ट्रेंडिंग खोज', 'TRENDING SEARCHES')}</div>
          <div class="chip-row" style="margin-bottom:14px;">
            ${['संसद', 'Team India', 'Delhi Jobs', 'बारिश अलर्ट'].map(tag => `<button class="chip" onclick="state.searchQuery='${tag}';render();">${tag}</button>`).join('')}
          </div>
          ${filtered.length === 0 ? `<div class="state-box"><div>🔍</div><div>${t('कोई परिणाम नहीं मिला', 'No matching results found')}</div></div>` :
            filtered.map(n => `
              <div class="news-card" onclick="go('article')">
                <img class="news-thumb" src="${n.img}" alt="res" />
                <div class="news-info">
                  <div class="news-title">${t(n.titleHi, n.titleEn)}</div>
                  <div class="meta-row"><span>${n.source}</span><span>${t(n.timeHi, n.timeEn)}</span></div>
                </div>
              </div>
            `).join('')
          }
        </div>
      `;
    }

    case 'videos':
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('home')">${icon('menu', 20)}</button>
          <div style="font-weight:800;font-size:17px;">${t('वीडियो न्यूज़', 'Video News')}</div>
          <button class="btn-outline" style="padding:5px 10px;font-size:11.5px;" onclick="state.videoMode=state.videoMode==='list'?'shorts':'list';render();">
            ${state.videoMode === 'list' ? t('📱 शॉर्ट्स मोड', '📱 Shorts Mode') : t('📋 कार्ड मोड', '📋 List Mode')}
          </button>
        </header>
        <div class="screen-body">
          ${state.videoMode === 'shorts' ? `
            <div class="shorts-card" style="background:linear-gradient(180deg, rgba(11,13,18,0.2) 0%, rgba(11,13,18,0.92) 100%), url('${NEWS[2].img}') center/cover;">
              <div style="position:absolute;right:14px;bottom:100px;display:flex;flex-direction:column;gap:16px;align-items:center;">
                <div style="text-align:center;font-size:11px;">❤️<br/>12K</div>
                <div style="text-align:center;font-size:11px;">🔖<br/>${t('सेव', 'Save')}</div>
                <div style="text-align:center;font-size:11px;">↗️<br/>${t('शेयर', 'Share')}</div>
              </div>
              <span class="live-pill" style="width:fit-content;margin-bottom:8px;">H24 SHORTS • 0:45</span>
              <div style="font-size:18px;font-weight:800;line-height:1.35;margin-bottom:6px;">${t('रोहित शर्मा का धमाकेदार शतक! देखें मैच के प्रमुख पल', 'Match Highlights: Explosive Century Powers India to Victory')}</div>
              <div style="font-size:12px;color:rgba(255,255,255,0.8);margin-bottom:10px;">${t('कैप्शन: टीम इंडिया ने अंतिम ओवरों में शानदार प्रदर्शन किया...', 'Captions: India dominated the powerplay with clean hitting...')}</div>
              <button class="btn-outline" style="width:fit-content;background:rgba(255,255,255,0.14);color:#FFFFFF;border-color:rgba(255,255,255,0.3);" onclick="go('article')">
                📰 ${t('पूरी ख़बर पढ़ें ›', 'Read Related Article ›')}
              </button>
            </div>
          ` : wrapStateView(`
            <div class="pad">
              <div class="chip-row" style="margin-bottom:12px;">
                ${[['सभी', 'All'], ['न्यूज़', 'News'], ['खेल', 'Sports'], ['मनोरंजन', 'Entertainment']].map(([hi, en], i) => `<button class="chip ${i === 0 ? 'active' : ''}">${t(hi, en)}</button>`).join('')}
              </div>
              ${[NEWS[2], NEWS[0]].map(v => `
                <div style="background:var(--bg-surface);border:1px solid var(--border);border-radius:12px;overflow:hidden;margin-bottom:14px;cursor:pointer;" onclick="state.videoMode='shorts';render();">
                  <div style="position:relative;height:185px;">
                    <img src="${v.img}" style="width:100%;height:100%;object-fit:cover;" alt="vid" />
                    <div style="position:absolute;inset:0;display:flex;align-items:center;justify-content:center;background:rgba(0,0,0,0.22);">
                      <div style="width:48px;height:48px;border-radius:50%;background:rgba(233,54,43,0.92);color:#fff;display:flex;align-items:center;justify-content:center;font-size:18px;">▶</div>
                    </div>
                    <span style="position:absolute;right:8px;bottom:8px;background:rgba(0,0,0,0.75);color:#fff;font-size:11px;padding:2px 7px;border-radius:6px;">0:45</span>
                  </div>
                  <div style="padding:10px 12px;">
                    <div style="font-weight:700;font-size:14.5px;margin-bottom:4px;">${t(v.titleHi, v.titleEn)}</div>
                    <div class="meta-row"><span>12K ${t('व्यूज़', 'views')} • ${t(v.timeHi, v.timeEn)}</span><span>👍 ↗️</span></div>
                  </div>
                </div>
              `).join('')}
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;

    case 'jobs': {
      const jobCats = [
        ['सभी', 'All'], ['नौकरियाँ', 'Jobs'], ['प्रॉपर्टी', 'Property'],
        ['वाहन', 'Vehicles'], ['इलेक्ट्रॉनिक्स', 'Electronics'], ['मोबाइल', 'Mobiles'],
        ['घरेलू सामान', 'Household'], ['स्थानीय सेवाएं', 'Services']
      ];
      return `
        ${statusBar()}
        <header class="app-bar">
          <div style="font-weight:800;font-size:17px;">${t('रोज़गार व क्लासिफाइड्स', 'Jobs & Classifieds')}</div>
          <div style="display:flex;gap:4px;">
            <button class="btn-primary" style="width:auto;padding:6px 12px;font-size:12px;" onclick="state.modal='postAd';render();">+ ${t('विज्ञापन दें', 'Post Ad')}</button>
          </div>
        </header>
        <div class="screen-body">
          ${wrapStateView(`
            <div class="pad">
              <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;">
                <span style="font-size:12.5px;font-weight:700;">📍 ${t('नई दिल्ली (15 किमी)', 'New Delhi (15 km)')}</span>
                <span style="font-size:12px;color:var(--blue);font-weight:700;">${t('फ़िल्टर', 'Filters')}</span>
              </div>
              <div class="chip-row" style="margin-bottom:12px;">
                ${jobCats.map(([hi, en], idx) => `<button class="chip ${state.jobCat === idx ? 'active' : ''}" onclick="state.jobCat=${idx};render();">${t(hi, en)}</button>`).join('')}
              </div>
              ${[
                { feat: true, price: '₹28,000 – ₹35,000 / mo', titleHi: 'फील्ड सेल्स एग्जीक्यूटिव (नौकरी) — नोएडा', titleEn: 'Field Sales Executive (Full-Time) — Noida', loc: 'Noida Sec-62 • Verified' },
                { feat: false, price: '₹42,500', titleHi: 'MacBook Air M1 (8GB/256GB) अच्छी स्थिति में', titleEn: 'MacBook Air M1 (8GB/256GB) Mint Condition', loc: 'South Ex, Delhi • 2h ago' },
                { feat: false, price: '₹14,000 / mo', titleHi: '2 BHK सेमी-फर्निश्ड फ़्लैट किराए के लिए', titleEn: '2 BHK Semi-Furnished Flat for Rent', loc: 'Dwarka Sec-12 • 5h ago' },
              ].map(item => `
                <div class="news-card" style="flex-direction:column;gap:6px;" onclick="go('chat')">
                  <div style="display:flex;justify-content:space-between;align-items:center;">
                    <span style="font-weight:800;color:var(--red);font-size:15px;">${item.price}</span>
                    ${item.feat ? `<span class="ad-badge" style="margin:0;">★ ${t('फ़ीचर्ड', 'FEATURED')}</span>` : ''}
                  </div>
                  <div style="font-weight:700;font-size:14.5px;">${t(item.titleHi, item.titleEn)}</div>
                  <div class="meta-row">
                    <span>📍 ${item.loc}</span>
                    <span style="color:var(--blue);font-weight:700;">${t('संपर्क करें ›', 'Contact Seller ›')}</span>
                  </div>
                </div>
              `).join('')}
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;
    }

    case 'community':
      return `
        ${statusBar()}
        <header class="app-bar">
          <div style="font-weight:800;font-size:17px;">${t('समुदाय', 'Community')}</div>
          <div style="display:flex;gap:6px;">
            <button class="btn-outline" style="padding:5px 10px;font-size:12px;" onclick="go('chat')">💬 ${t('चैट', 'Chat')}</button>
          </div>
        </header>
        <div class="screen-body">
          ${wrapStateView(`
            <div class="pad">
              <div class="chip-row" style="margin-bottom:12px;">
                <button class="chip active">${t('दिल्ली समुदाय', 'Delhi City')}</button>
                <button class="chip">${t('टेक और स्टार्टअप', 'Tech & Startups')}</button>
                <button class="chip">${t('क्रिकेट क्लब', 'Cricket Club')}</button>
              </div>

              <div class="news-card" style="flex-direction:column;gap:10px;">
                <div style="display:flex;justify-content:space-between;align-items:center;">
                  <div>
                    <div style="font-weight:700;font-size:13.5px;">अमित वर्मा <span style="color:var(--blue);font-size:11px;">✓</span></div>
                    <div style="font-size:11.5px;color:var(--text-secondary);">${t('नई दिल्ली • 20 मिनट पहले', 'New Delhi • 20m ago')}</div>
                  </div>
                  <button class="btn-outline" style="padding:3px 8px;font-size:11px;" onclick="state.modal='moderate';render();">🛡️ ${t('रिपोर्ट', 'Report')}</button>
                </div>
                <div style="font-size:14px;line-height:1.5;">
                  ${t('क्या आपके क्षेत्र में मेट्रो के नए रूट से यात्रा का समय कम हुआ है? अपनी राय वोट करें:', 'Has the new Metro extension reduced your daily commute? Vote below:')}
                </div>
                ${[
                  ['हाँ, काफ़ी समय बचता है', 'Yes, saves 20+ mins', '68%'],
                  ['थोड़ा सुधार हुआ है', 'Moderate improvement', '24%'],
                  ['अभी भी भीड़ ज़्यादा है', 'Still crowded', '8%'],
                ].map(([hi, en, pct], idx) => `
                  <div onclick="state.pollVote=${idx};render();" style="border:1px solid ${state.pollVote === idx ? 'var(--red)' : 'var(--border)'};background:${state.pollVote === idx ? 'rgba(233,54,43,0.08)' : 'var(--bg-alt)'};padding:8px 10px;border-radius:8px;display:flex;justify-content:space-between;font-size:13px;cursor:pointer;">
                    <span>${t(hi, en)}</span>
                    <strong>${state.pollVote !== null ? pct : ''}</strong>
                  </div>
                `).join('')}
                <div class="meta-row"><span>❤️ 142 • 💬 28 ${t('टिप्पणियाँ', 'comments')}</span><span style="color:var(--blue);font-weight:700;">+ ${t('फ़ॉलो करें', 'Follow')}</span></div>
              </div>
            </div>
          `)}
        </div>
        ${bottomNav()}
      `;

    case 'chat':
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('community')">${icon('arrow-left', 20)}</button>
          <div style="flex:1;padding-left:6px;">
            <div style="font-weight:700;font-size:14.5px;">रोहित मेहता</div>
            <div style="font-size:11px;color:var(--success);">● ${t('ऑनलाइन • सत्यापित विक्रेता', 'Online • Verified User')}</div>
          </div>
          <button class="btn-outline" style="padding:4px 8px;font-size:11px;color:var(--red);" onclick="state.modal='moderate';render();">🛡️ ${t('ब्लॉक/रिपोर्ट', 'Block/Report')}</button>
        </header>
        <div class="screen-body pad" style="display:flex;flex-direction:column;justify-content:space-between;">
          <div style="display:flex;flex-direction:column;">
            <div style="text-align:center;font-size:11px;color:var(--text-secondary);background:var(--bg-alt);padding:6px 10px;border-radius:8px;margin-bottom:12px;">
              🛡️ ${t('सुरक्षा टिप: एडवांस पेमेंट करने से पहले सामान स्वयं जांचें।', 'Safety Tip: Inspect items in person before sending advance payment.')}
            </div>
            ${state.messages.map(m => `
              <div class="bubble ${m.out ? 'out' : 'in'}">
                <div>${t(m.textHi, m.textEn)}</div>
                <div style="font-size:10px;opacity:0.7;text-align:right;margin-top:3px;">${m.time}</div>
              </div>
            `).join('')}
          </div>
        </div>
        <div style="padding:8px 12px;background:var(--bg-surface);border-top:1px solid var(--border);display:flex;gap:8px;align-items:center;">
          <input value="${state.chatInput}" oninput="state.chatInput=this.value;" placeholder="${t('संदेश लिखें...', 'Type a message...')}"
            style="flex:1;background:var(--bg-alt);border:1px solid var(--border);border-radius:999px;padding:8px 14px;font-size:13.5px;color:var(--text-primary);font-family:inherit;outline:none;" />
          <button class="btn-primary" style="width:auto;padding:8px 14px;border-radius:999px;" onclick="if(state.chatInput.trim()){state.messages.push({out:true,textHi:state.chatInput,textEn:state.chatInput,time:'Now'});state.chatInput='';render();}">
            ${t('भेजें', 'Send')}
          </button>
        </div>
      `;

    case 'profile':
      return `
        ${statusBar()}
        <header class="app-bar">
          <div style="font-weight:800;font-size:17px;">${t('मेरी प्रोफ़ाइल', 'My Profile')}</div>
          <button class="icon-btn" onclick="go('settings')">${icon('settings', 20)}</button>
        </header>
        <div class="screen-body pad">
          <div style="background:var(--bg-surface);border:1px solid var(--border);border-radius:14px;padding:14px;display:flex;align-items:center;gap:12px;margin-bottom:14px;">
            <div style="width:52px;height:52px;border-radius:50%;background:var(--blue);color:#fff;display:flex;align-items:center;justify-content:center;font-weight:800;font-size:18px;">AK</div>
            <div style="flex:1;">
              <div style="font-weight:800;font-size:16px;">अर्जुन कुमार</div>
              <div style="font-size:12px;color:var(--text-secondary);">📍 ${t('नई दिल्ली • हिन्दी / English', 'New Delhi • Hindi / English')}</div>
            </div>
          </div>
          ${[
            ['🔖', 'सहेजी गई ख़बरें (Saved News)', 'Saved News & Offline Cache', 'home'],
            ['📰', 'फ़ॉलो किए गए विषय और प्रकाशक', 'Followed Topics & Publishers', 'categories'],
            ['💼', 'मेरे क्लासिफाइड विज्ञापन', 'My Listings & Inquiries', 'jobs'],
            ['👥', 'मेरे समुदाय', 'My Communities', 'community'],
            ['⚙️', 'भाषा, थीम और सेटिंग्स', 'Language, Theme & Settings', 'settings'],
          ].map(([em, hi, en, dest]) => `
            <div class="news-card" style="align-items:center;justify-content:space-between;" onclick="go('${dest}')">
              <span style="font-weight:600;font-size:14px;">${em} &nbsp;${t(hi, en)}</span>
              <span>›</span>
            </div>
          `).join('')}
        </div>
        ${bottomNav()}
      `;

    case 'settings':
      return `
        ${statusBar()}
        <header class="app-bar">
          <button class="icon-btn" onclick="go('profile')">${icon('arrow-left', 20)}</button>
          <div style="font-weight:800;font-size:17px;">${t('सेटिंग्स', 'Settings')}</div>
          <div style="width:38px;"></div>
        </header>
        <div class="screen-body pad">
          <div class="news-card" style="justify-content:space-between;align-items:center;" onclick="setLang(state.lang==='hi'?'en':'hi')">
            <div>
              <div style="font-weight:700;font-size:14px;">🌐 ${t('ऐप और समाचार भाषा', 'App & Content Language')}</div>
              <div style="font-size:12px;color:var(--text-secondary);">${t('वर्तमान: हिन्दी (बदलने के लिए टैप करें)', 'Current: English (Tap to switch)')}</div>
            </div>
            <span class="live-pill">${state.lang.toUpperCase()}</span>
          </div>

          <div class="news-card" style="justify-content:space-between;align-items:center;" onclick="setTheme(state.theme==='light'?'dark':'light')">
            <div>
              <div style="font-weight:700;font-size:14px;">🌓 ${t('थीम मोड', 'Appearance Theme')}</div>
              <div style="font-size:12px;color:var(--text-secondary);">${t('लाइट / डार्क मोड बदलें', 'Switch Light / Dark mode')}</div>
            </div>
            <span class="chip active">${state.theme.toUpperCase()}</span>
          </div>

          <div class="news-card" style="justify-content:space-between;align-items:center;">
            <div>
              <div style="font-weight:700;font-size:14px;">💾 ${t('ऑफ़लाइन न्यूज़ कैश व डेटा सेवर', 'Offline Cache & Data Saver')}</div>
              <div style="font-size:12px;color:var(--text-secondary);">${t('केवल Wi-Fi पर HD इमेज लोड करें', 'Low-RAM optimized • 18 MB cached')}</div>
            </div>
            <span style="color:var(--success);font-weight:700;font-size:12px;">ON</span>
          </div>

          <div class="news-card" style="justify-content:space-between;align-items:center;">
            <div>
              <div style="font-weight:700;font-size:14px;">🔔 ${t('ब्रेकिंग न्यूज़ नोटिफ़िकेशन', 'Breaking News Alerts')}</div>
              <div style="font-size:12px;color:var(--text-secondary);">${t('बैटरी-अनुकूल बैकग्राउंड सिंक', 'Battery-friendly background sync')}</div>
            </div>
            <span style="color:var(--success);font-weight:700;font-size:12px;">ON</span>
          </div>
        </div>
      `;
  }
}

function renderModal() {
  if (!state.modal) return '';
  if (state.modal === 'moderate') {
    return `
      <div class="sheet-backdrop" onclick="state.modal=null;render();">
        <div class="sheet" onclick="event.stopPropagation();">
          <h3 style="font-size:16px;font-weight:800;margin-bottom:10px;">🛡️ ${t('सुरक्षा और मॉडरेशन', 'Safety & Moderation')}</h3>
          <p style="font-size:13px;color:var(--text-secondary);margin-bottom:12px;">${t('स्पैम, गलत जानकारी या अनुचित व्यवहार की रिपोर्ट करें:', 'Report spam, misinformation, or abusive behavior:')}</p>
          ${[
            ['स्पैम या धोखाधड़ी', 'Spam or Scam'],
            ['भ्रामक या झूठी ख़बर', 'Misleading Information'],
            ['उपयोगकर्ता को ब्लॉक करें', 'Block This User'],
          ].map(([hi, en]) => `<button class="btn-outline" style="width:100%;margin-bottom:8px;text-align:left;" onclick="state.modal=null;render();">${t(hi, en)}</button>`).join('')}
          <button class="btn-primary" onclick="state.modal=null;render();">${t('बंद करें', 'Close')}</button>
        </div>
      </div>
    `;
  }
  if (state.modal === 'postAd') {
    return `
      <div class="sheet-backdrop" onclick="state.modal=null;render();">
        <div class="sheet" onclick="event.stopPropagation();">
          <h3 style="font-size:16px;font-weight:800;margin-bottom:10px;">+ ${t('नया विज्ञापन पोस्ट करें', 'Create New Listing')}</h3>
          <input placeholder="${t('शीर्षक (जैसे: ऑफिस असिस्टेंट / iPhone 13)', 'Listing Title')}" style="width:100%;padding:10px;border-radius:8px;border:1px solid var(--border);margin-bottom:8px;background:var(--bg-alt);color:var(--text-primary);" />
          <input placeholder="${t('कीमत या वेतन (₹)', 'Price or Salary (₹)')}" style="width:100%;padding:10px;border-radius:8px;border:1px solid var(--border);margin-bottom:12px;background:var(--bg-alt);color:var(--text-primary);" />
          <button class="btn-primary" onclick="state.modal=null;render();">${t('समीक्षा के लिए भेजें', 'Submit Listing')}</button>
        </div>
      </div>
    `;
  }
  return '';
}

function render() {
  renderSidebar();
  const frame = document.getElementById('phoneFrame');
  frame.className = `phone-frame ${state.viewport === 'budget' ? 'budget' : ''}`;
  frame.innerHTML = renderScreen() + renderModal();
}

render();
