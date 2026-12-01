// Conventional commits, checked on pull requests (.github/workflows/commitlint.yml).
// The commit types decide the next version: see RELEASING.md.
export default {
  extends: ['@commitlint/config-conventional'],
  rules: {
    // Existing scopes include MATLAB, UMCSENT and Linux/C
    'scope-case': [0],
    'subject-case': [0],
    'body-max-line-length': [1, 'always', 100],
  },
};
