// Flat ESLint config for the PRN Generator. Kept to high-signal rules only:
// catch typos and real bugs (undefined names, duplicate keys, unreachable code,
// accidental reassignment) without a wall of style opinions. Run: npm run lint.
import globals from 'globals';

const common = {
  rules: {
    'no-undef': 'error',
    'no-dupe-keys': 'error',
    'no-unreachable': 'error',
    'no-constant-condition': 'error',
    'no-const-assign': 'error',
    'no-func-assign': 'error',
    'no-redeclare': 'error',
    'no-unused-vars': ['warn', { args: 'none', caughtErrors: 'none', varsIgnorePattern: '^_' }],
  },
};

export default [
  {
    // generated data and vendored glue are not ours to lint
    ignores: [
      'web/geo-data.js',
      'web/zone-data.js',
      'web/voacapl_lib.js',
      'web/vendor/**',
    ],
  },
  {
    // the hand-written ES modules of the app (loaded by <script type="module">)
    files: ['web/app.js', 'web/deck.js', 'web/geo.js', 'web/parse.js', 'web/prn.js', 'web/zip.js', 'web/version.js'],
    languageOptions: {
      ecmaVersion: 2022,
      sourceType: 'module',
      globals: {
        ...globals.browser,
        L: 'readonly',             // Leaflet, classic script (vendor/leaflet/leaflet.js)
      },
    },
    ...common,
  },
  {
    // voacap-worker.js: a classic web worker that importScripts the Emscripten glue
    files: ['web/voacap-worker.js'],
    languageOptions: {
      ecmaVersion: 2022,
      sourceType: 'script',
      globals: {
        ...globals.worker,
        createVoacap: 'readonly',  // from importScripts('voacapl_lib.js')
      },
    },
    ...common,
  },
  {
    // ga.js: a classic script, no imports
    files: ['web/ga.js'],
    languageOptions: {
      ecmaVersion: 2022,
      sourceType: 'script',
      globals: { ...globals.browser },
    },
    ...common,
  },
];
