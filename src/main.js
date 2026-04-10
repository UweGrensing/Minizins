import { LoanCalculator } from './logic/calculator.js';

const i18n = {
  de: {
    loan_parameters: "Kreditparameter",
    loan_amount: "Kreditbetrag",
    interest_rate: "Zinssatz",
    installment: "Ratenhöhe",
    duration: "Laufzeit (Monate)",
    residual_value: "Restwert",
    advanced_settings: "Erweiterte Einstellungen",
    repayment_clearings: "Tilgungsverrechnungen / Jahr",
    interest_clearings: "Zinsverrechnungen / Jahr",
    payments_per_year: "Raten pro Jahr",
    vgz_label: "Vorgezogene Rate in Tagen",
    copy: "Ergebnis kopieren",
    print: "Drucken",
    summary: "Zusammenfassung",
    enter_values: "Geben Sie Werte ein und klicken Sie auf das Fragezeichen zum Berechnen.",
    calculated: "Berechnet: {value}",
    summary_text: "Ein Kredit über {betrag} € mit {zins}% Zinsen über {laufzeit} Monate führt zu einer Rate von {rate} €."
  },
  en: {
    loan_parameters: "Loan Parameters",
    loan_amount: "Loan Amount",
    interest_rate: "Interest Rate",
    installment: "Installment",
    duration: "Duration (Months)",
    residual_value: "Residual Value",
    advanced_settings: "Advanced Settings",
    repayment_clearings: "Repayment Clearings / Year",
    interest_clearings: "Interest Clearings / Year",
    payments_per_year: "Payments / Year",
    vgz_label: "Advanced Payment Days",
    copy: "Copy Results",
    print: "Print Result",
    summary: "Quick Summary",
    enter_values: "Enter values and click the question marks to calculate.",
    calculated: "Calculated: {value}",
    summary_text: "A loan of {betrag} € with {zins}% interest over {laufzeit} months results in an installment of {rate} €."
  }
};

let currentLang = 'de';

function updateUI() {
  document.querySelectorAll('[data-i18n]').forEach(el => {
    const key = el.getAttribute('data-i18n');
    if (i18n[currentLang][key]) {
      el.textContent = i18n[currentLang][key];
    }
  });
  updateSummary();
}

const inputs = {
  betrag: document.getElementById('betrag'),
  zins: document.getElementById('zins'),
  rate: document.getElementById('rate'),
  laufzeit: document.getElementById('laufzeit'),
  restwert: document.getElementById('restwert'),
  tilgungen: document.getElementById('tilgungen'),
  zinsverr: document.getElementById('zinsverr'),
  rpj: document.getElementById('rpj'),
  vgz: document.getElementById('vgz')
};

function getCalculator() {
  return new LoanCalculator({
    betrag: parseFloat(inputs.betrag.value) || 0,
    zinssatz: (parseFloat(inputs.zins.value) || 0) / 100,
    ratenhoehe: parseFloat(inputs.rate.value) || 0,
    laufzeit: parseFloat(inputs.laufzeit.value) || 0,
    restwert: parseFloat(inputs.restwert.value) || 0,
    tilgungsVerr: parseInt(inputs.tilgungen.value) || 12,
    zinsVerr: parseInt(inputs.zinsverr.value) || 12,
    rpj: parseInt(inputs.rpj.value) || 12,
    vgz: parseInt(inputs.vgz.value) || 0
  });
}

function updateSummary() {
  const summaryEl = document.getElementById('summary-content');
  const b = inputs.betrag.value;
  const z = inputs.zins.value;
  const l = inputs.laufzeit.value;
  const r = inputs.rate.value;
  
  if (!b && !z && !l && !r) {
    summaryEl.textContent = i18n[currentLang].enter_values;
    return;
  }

  let text = i18n[currentLang].summary_text
    .replace('{betrag}', b || '...')
    .replace('{zins}', z || '...')
    .replace('{laufzeit}', l || '...')
    .replace('{rate}', r || '...');
  
  summaryEl.textContent = text;
}

// Calculation Actions
document.getElementById('calc-betrag').addEventListener('click', () => {
  const calc = getCalculator();
  inputs.betrag.value = calc.calculateLoanAmount().toFixed(2);
  updateSummary();
});

document.getElementById('calc-zins').addEventListener('click', () => {
  const calc = getCalculator();
  inputs.zins.value = (calc.calculateInterestRate() * 100).toFixed(3);
  updateSummary();
});

document.getElementById('calc-rate').addEventListener('click', () => {
  const calc = getCalculator();
  inputs.rate.value = calc.calculateInstallment().toFixed(2);
  updateSummary();
});

document.getElementById('calc-laufzeit').addEventListener('click', () => {
  const calc = getCalculator();
  inputs.laufzeit.value = Math.round(calc.calculateDuration());
  updateSummary();
});

document.getElementById('calc-restwert').addEventListener('click', () => {
  const calc = getCalculator();
  inputs.restwert.value = calc.calculateResidualValue().toFixed(2);
  updateSummary();
});

// Utils
document.getElementById('lang-toggle').addEventListener('click', () => {
  currentLang = currentLang === 'de' ? 'en' : 'de';
  updateUI();
});

document.getElementById('theme-switch').addEventListener('click', () => {
  const body = document.body;
  const isDark = body.getAttribute('data-theme') !== 'light';
  body.setAttribute('data-theme', isDark ? 'light' : 'dark');
  document.getElementById('theme-switch').textContent = isDark ? '☀️' : '🌙';
});

document.getElementById('copy-btn').addEventListener('click', () => {
  const text = document.getElementById('summary-content').textContent;
  navigator.clipboard.writeText(text);
  alert(currentLang === 'de' ? 'Kopiert!' : 'Copied!');
});

document.getElementById('print-btn').addEventListener('click', () => {
  window.print();
});

// Initialize
updateUI();
updateSummary();
