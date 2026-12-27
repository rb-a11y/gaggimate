import PropTypes from 'prop-types';
import { Trans, useLingui } from '@lingui/react/macro';

export function DoubleTapTareCard({ formData, onChange }) {
  const { t } = useLingui();
  const toggle = (key, label) => (
    <label className='flex items-center justify-between'>
      <span className='text-sm font-medium'>{label}</span>
      <input
        id={key}
        name={key}
        type='checkbox'
        className='toggle toggle-primary'
        checked={!!formData[key]}
        onChange={onChange(key)}
      />
    </label>
  );
  const number = (key, label, min, max) => (
    <label className='text-sm font-medium'>
      {label}
      <input
        id={key}
        name={key}
        type='number'
        className='input input-bordered mt-2 w-full'
        min={min}
        max={max}
        value={formData[key] ?? ''}
        onChange={onChange(key)}
      />
    </label>
  );

  return (
    <div className='bg-base-200 mt-4 space-y-4 rounded-lg p-4'>
      {toggle('doubleTapTareEnabled', <span className='text-xl'>{t`Double Tap Tare`}</span>)}
      {formData.doubleTapTareEnabled && (
        <div className='border-base-300 space-y-4 border-t pt-4'>
          <p className='text-sm opacity-70'>
            <Trans>
              Tap the Bluetooth scale twice to tare it. Ignored while a shot or grind is running.
            </Trans>
          </p>
          {toggle('doubleTapTareActionEnabled', t`Double tap to tare`)}
          {toggle('tripleTapTimerEnabled', t`Triple tap to control the scale timer`)}
          <div className='grid grid-cols-2 gap-4'>
            {number('doubleTapPeakG', t`Tap strength (g)`, 1, 500)}
            {number('doubleTapWindowMs', t`Time between taps (ms)`, 100, 2000)}
          </div>
        </div>
      )}
    </div>
  );
}

DoubleTapTareCard.propTypes = {
  formData: PropTypes.object.isRequired,
  onChange: PropTypes.func.isRequired,
};
