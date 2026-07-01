
export const OPERATING = {
  INIT : "init",
  READY : "ready",
  TERMINATE : "terminate",
}

export class OperatingDoneState{
  constructor() {
    this[OPERATING.INIT] = false;
    this[OPERATING.READY] = false;
    this[OPERATING.TERMINATE] = false;
  }
}