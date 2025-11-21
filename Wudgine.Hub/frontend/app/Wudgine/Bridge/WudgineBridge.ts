// window.Wudgine.WudgineBridge = {
//     isReady: false,
//     _onReadyCallbacks: [],
//     onReady(callback) {
//         if (this.isReady) {
//             callback();
//         } else {
//             this._onReadyCallbacks.push(callback);
//         }
//     },
//     _setReady() {
//         this.isReady = true;
//         this._onReadyCallbacks.forEach(callback => callback());
//         this._onReadyCallbacks = [];
//     }
// };