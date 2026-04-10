/**
 * Financial calculation logic ported from MINIZINS.C
 */

export class LoanCalculator {
  constructor(params = {}) {
    this.betrag = params.betrag || 0;
    this.zinssatz = params.zinssatz || 0; // decimal, e.g. 0.05
    this.ratenhoehe = params.ratenhoehe || 0;
    this.laufzeit = params.laufzeit || 0; // months
    this.restwert = params.restwert || 0;
    this.tilgungsVerr = params.tilgungsVerr || 12;
    this.zinsVerr = params.zinsVerr || 12;
    this.rpj = params.rpj || 12;
    this.vgz = params.vgz || 0;
  }

  getAdjustedParams() {
    let i = this.zinssatz;
    let zvj = this.zinsVerr;
    let tvj = this.tilgungsVerr;
    let lz = this.laufzeit / 12;

    if (this.laufzeit < 12) {
      lz = 1;
      i = i * this.laufzeit / 12;
    }

    if (zvj > tvj) {
      i = (Math.pow(1 + i / zvj, zvj / tvj) - 1) * tvj;
      zvj = tvj;
    }

    const ew = Math.pow(1 + i / zvj, lz * zvj);
    const adjustment = ((tvj / zvj - 1) * i / (zvj * 2)) + (tvj / zvj) + (tvj * this.vgz * i / 360);

    return { i, zvj, tvj, lz, ew, adjustment };
  }

  calculateInstallment() {
    const { i, zvj, tvj, ew, adjustment } = this.getAdjustedParams();
    const rpj = this.rpj;

    if (i > 0) {
      const rh = (this.restwert - (ew * this.betrag)) / (((1 - ew) / (i / zvj)) * adjustment);
      this.ratenhoehe = rh * tvj / rpj;
    } else {
      this.ratenhoehe = (this.betrag / this.laufzeit) * (12 / rpj);
    }
    return this.ratenhoehe;
  }

  calculateResidualValue() {
    const { i, zvj, tvj, ew, adjustment } = this.getAdjustedParams();
    const rpj = this.rpj;
    const tk = this.ratenhoehe * (rpj / tvj);

    if (i > 0) {
      this.restwert = tk * (1 - ew) * (zvj / i) * adjustment + ew * this.betrag;
    } else {
      // Linear residual value if interest is 0
      this.restwert = this.betrag - (this.ratenhoehe * (rpj / 12) * this.laufzeit);
    }
    return this.restwert;
  }

  calculateLoanAmount() {
    const { i, zvj, ew, adjustment } = this.getAdjustedParams();
    const rpj = this.rpj;
    const tvj = this.tilgungsVerr;
    const tk = this.ratenhoehe * (rpj / tvj);

    this.betrag = (this.restwert - tk * (1 - ew) * (zvj / i) * adjustment) / ew;
    return this.betrag;
  }

  calculateDuration() {
    const { i, zvj, tvj, adjustment } = this.getAdjustedParams();
    const rpj = this.rpj;
    const tk = this.ratenhoehe * (rpj / tvj);

    const y = tk * adjustment;
    const lz = Math.log((this.restwert * (i / zvj) - y) / ((i * this.betrag) / zvj - y)) / (zvj * Math.log(1 + i / zvj));
    
    this.laufzeit = lz * 12;
    return this.laufzeit;
  }

  calculateInterestRate() {
    const tvj = this.tilgungsVerr;
    const rpj = this.rpj;
    const tk = this.ratenhoehe * (rpj / tvj);
    const lz = this.laufzeit / 12;
    const zvjOrig = this.zinsVerr;
    const vgz = this.vgz;

    let currentI = this.zinssatz || 0.05; // Initial guess
    let d = 1;
    let iterations = 0;

    while (d > 0.000000001 && iterations < 1000) {
      let i = currentI;
      let zvj = zvjOrig;
      
      // We need to mirror the adjustment logic inside the loop if we want to solve for the original rate
      // However, the C code's interactive loop seems simplified or meant for specific cases.
      // Re-examining BerZinssatz in C:
      /*
      zv=(double)pmz->ZinsVerr;
      tv=(double)pmz->TilgungsVerr;
      tk=pmz->Ratenhoehe*((double)pmz->RpJ/tv);
      lz=pmz->Laufzeit/12.;
      
      do {
        ew=pow(1+pmz->Zinssatz/zv,lz*zv);
        i1=(tk*(1.-ew)*((tv*pmz->Zinssatz-zv*pmz->Zinssatz+2.*tv*zv)/(2*zv)+((zv*tv*pmz->VgZ*pmz->Zinssatz)/360)))/(pmz->Restwert-(ew*pmz->Betrag));
        d=fabs(i1-pmz->Zinssatz);
        pmz->Zinssatz=i1;
      } while (d>0.000000001);
      */
      
      const ew = Math.pow(1 + i / zvj, lz * zvj);
      const i1 = (tk * (1 - ew) * ((tvj * i - zvj * i + 2 * tvj * zvj) / (2 * zvj) + ((zvj * tvj * vgz * i) / 360))) / (this.restwert - (ew * this.betrag));
      
      d = Math.abs(i1 - currentI);
      currentI = i1;
      iterations++;
    }

    this.zinssatz = currentI;
    return this.zinssatz;
  }
}
